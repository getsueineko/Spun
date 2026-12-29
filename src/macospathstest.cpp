#include "macospaths.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QScopeGuard>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

namespace {

#ifdef Q_OS_MACOS
QStringList existingSystemDirs()
{
    QStringList dirs;
    for (const QString &dir : {QStringLiteral("/opt/homebrew/bin"), QStringLiteral("/usr/local/bin")}) {
        if (QFileInfo(dir).isDir())
            dirs << dir;
    }
    return dirs;
}

bool createNode(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    const QByteArray script("#!/bin/sh\nexit 0\n");
    const bool written = file.write(script) == script.size();
    file.close();
    return written && file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
}
#endif

} // namespace

class MacosPathsTest : public QObject {
    Q_OBJECT
private slots:
    void missingDirectoriesAreOmitted()
    {
#ifdef Q_OS_MACOS
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        const QString home = temp.path();
        const QString original = QStringLiteral("/usr/bin:/bin");

        const QString result = SpunPaths::augmentedPath(original, home);
        const QStringList entries = result.split(QLatin1Char(':'));
        QVERIFY(!entries.contains(home + "/bin"));
        QVERIFY(!entries.contains(home + "/.local/bin"));

        QStringList expected;
        expected << existingSystemDirs() << QStringLiteral("/usr/bin") << QStringLiteral("/bin");
        QCOMPARE(entries, expected);
#else
        QSKIP("macOS-only behavior");
#endif
    }

    void existingUserDirsPrependBeforeOriginalPath()
    {
#ifdef Q_OS_MACOS
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        QDir homeDir(temp.path());
        QVERIFY(homeDir.mkpath(QStringLiteral("bin")));
        QVERIFY(homeDir.mkpath(QStringLiteral(".local/bin")));
        const QString home = temp.path();
        const QString original = QStringLiteral("/custom/tools:/usr/bin:/bin");

        QStringList expected;
        expected << home + "/bin" << home + "/.local/bin" << existingSystemDirs()
                 << QStringLiteral("/custom/tools") << QStringLiteral("/usr/bin") << QStringLiteral("/bin");
        QCOMPARE(SpunPaths::augmentedPath(original, home).split(QLatin1Char(':')), expected);
#else
        QSKIP("macOS-only behavior");
#endif
    }

    void skipsExistingEntriesAndIsIdempotent()
    {
#ifdef Q_OS_MACOS
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        QDir homeDir(temp.path());
        QVERIFY(homeDir.mkpath(QStringLiteral("bin")));
        QVERIFY(homeDir.mkpath(QStringLiteral(".local/bin")));
        const QString home = temp.path();
        const QString original = home + "/bin:/usr/bin:/bin";

        const QString result = SpunPaths::augmentedPath(original, home);
        QCOMPARE(result.count(home + "/bin"), 1);
        const QStringList entries = result.split(QLatin1Char(':'));
        QVERIFY(entries.contains(home + "/.local/bin"));
        QVERIFY(entries.indexOf(home + "/.local/bin") < entries.indexOf(home + "/bin"));
        QCOMPARE(SpunPaths::augmentedPath(result, home), result);
#else
        QSKIP("macOS-only behavior");
#endif
    }

    void emptyPathHasNoEmptyEntries()
    {
#ifdef Q_OS_MACOS
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        QDir homeDir(temp.path());
        QVERIFY(homeDir.mkpath(QStringLiteral("bin")));
        QVERIFY(homeDir.mkpath(QStringLiteral(".local/bin")));
        const QString home = temp.path();

        QStringList expected;
        expected << home + "/bin" << home + "/.local/bin" << existingSystemDirs();
        const QString result = SpunPaths::augmentedPath(QString(), home);
        QCOMPARE(result.split(QLatin1Char(':')), expected);
#else
        QSKIP("macOS-only behavior");
#endif
    }

    void processPathFindsUserNode()
    {
#ifdef Q_OS_MACOS
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        const QString home = temp.path();
        QVERIFY(QDir(home).mkdir(QStringLiteral("bin")));
        const QString node = home + "/bin/node";
        QVERIFY(createNode(node));

        const QByteArray oldPath = qgetenv("PATH");
        const QByteArray oldHome = qgetenv("HOME");
        const auto restore = qScopeGuard([&] {
            if (oldPath.isNull()) qunsetenv("PATH");
            else qputenv("PATH", oldPath);
            if (oldHome.isNull()) qunsetenv("HOME");
            else qputenv("HOME", oldHome);
        });
        qputenv("HOME", home.toLocal8Bit());
        qputenv("PATH", "/usr/bin:/bin");
        SpunPaths::augmentProcessPath();
        const QString found = QStandardPaths::findExecutable(QStringLiteral("node"));
        QVERIFY2(!found.isEmpty(), "augmented PATH must expose the user node binary");
        QCOMPARE(QFileInfo(found).canonicalFilePath(), QFileInfo(node).canonicalFilePath());
#else
        QSKIP("macOS-only behavior");
#endif
    }

    void nonAppleIsNoOp()
    {
#ifndef Q_OS_MACOS
        const QString original = QStringLiteral("/usr/bin:/bin");
        QCOMPARE(SpunPaths::augmentedPath(original, QStringLiteral("/tmp")), original);
        const QByteArray oldPath = qgetenv("PATH");
        const auto restore = qScopeGuard([&] {
            if (oldPath.isNull()) qunsetenv("PATH");
            else qputenv("PATH", oldPath);
        });
        qputenv("PATH", original.toLocal8Bit());
        SpunPaths::augmentProcessPath();
        QCOMPARE(qgetenv("PATH"), original.toLocal8Bit());
#else
        QSKIP("non-Apple behavior");
#endif
    }
};

QTEST_GUILESS_MAIN(MacosPathsTest)
#include "macospathstest.moc"
