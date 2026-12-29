#pragma once

#include <QByteArray>
#include <QDir>
#include <QFileInfo>
#include <QString>
#include <QStringList>
#include <QtGlobal>

namespace SpunPaths {

// Finder launches apps with a minimal PATH, so prepend the usual Homebrew and
// user-local directories when they exist instead of relying on shell profiles.
inline QString augmentedPath(const QString &currentPath, const QString &home)
{
#ifdef Q_OS_MACOS
    QStringList candidates;
    if (!home.isEmpty()) {
        const QDir homeDir(home);
        candidates << homeDir.filePath(QStringLiteral("bin"))
                   << homeDir.filePath(QStringLiteral(".local/bin"));
    }
    candidates << QStringLiteral("/opt/homebrew/bin")
               << QStringLiteral("/usr/local/bin");

    const QStringList existing = currentPath.isEmpty()
        ? QStringList()
        : currentPath.split(QLatin1Char(':'), Qt::KeepEmptyParts);
    QStringList missing;
    for (const QString &dir : candidates) {
        if (!QFileInfo(dir).isDir()) continue;
        if (existing.contains(dir) || missing.contains(dir)) continue;
        missing << dir;
    }
    if (missing.isEmpty()) return currentPath;
    if (existing.isEmpty()) return missing.join(QLatin1Char(':'));
    return (missing + existing).join(QLatin1Char(':'));
#else
    Q_UNUSED(home);
    return currentPath;
#endif
}

inline void augmentProcessPath()
{
#ifdef Q_OS_MACOS
    const QString current = QString::fromLocal8Bit(qgetenv("PATH"));
    const QString updated = augmentedPath(current, QDir::homePath());
    if (updated != current) qputenv("PATH", updated.toLocal8Bit());
#endif
}

} // namespace SpunPaths
