#include "VersionInfo.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStringList>

namespace AppVersion {

namespace {

Info& currentStorage()
{
    static Info info = defaultInfo();
    return info;
}

QString writableFallbackPath()
{
    const QDir currentDir = QDir::current();
    if (QFileInfo::exists(currentDir.filePath("CMakeLists.txt"))) {
        return currentDir.filePath("config/version.json");
    }

    const QDir appDir(QCoreApplication::applicationDirPath());
    const QDir sourceRoot(appDir.filePath("../../"));
    if (QFileInfo::exists(sourceRoot.filePath("CMakeLists.txt"))) {
        return sourceRoot.filePath("config/version.json");
    }

    return appDir.filePath("config/version.json");
}

QString stringValue(const QJsonObject& json, const char* key, const QString& fallback)
{
    const QString value = json.value(QLatin1String(key)).toString();
    return value.isEmpty() ? fallback : value;
}

} // namespace

Info defaultInfo()
{
    Info info;
    info.applicationName = QStringLiteral("loomvision-blueprint-engine");
    info.displayName = QStringLiteral("LoomVision Blueprint Engine");
    info.windowTitle = QStringLiteral("LoomVisionBlueprintEngine");
    info.version = QStringLiteral("0.1.0");
    info.company = QStringLiteral("MTT");
    info.slogan = QString::fromUtf8(u8"\u7ec7\u5fae\u6210\u76ee\uff0c\u4e00\u77ac\u5373\u771f");
    info.startupMessage = QString::fromUtf8(
        u8"\u6b22\u8fce\u4f7f\u7528\u7ec7\u76ee\u89c6\u89c9\u5f15\u64ce\uff01\u5f00\u53d1\u7248\u672c ");
    info.aboutDescription = QString::fromUtf8(
        u8"LoomVisionBlueprintEngine \u662f\u4e00\u4e2a\u57fa\u4e8e Qt \u4e0e QtNodes "
        u8"\u7684\u53ef\u89c6\u5316\u6d41\u7a0b\u7f16\u8f91\u5668\u3002");
    info.showVersionInWindowTitle = true;
    return info;
}

QString versionFilePath()
{
    const QDir appDir(QCoreApplication::applicationDirPath());
    const QStringList candidates{
        QDir::current().filePath("config/version.json"),
        appDir.filePath("config/version.json"),
        appDir.filePath("../config/version.json"),
        appDir.filePath("../../config/version.json")};

    for (const QString& candidate : candidates) {
        if (QFileInfo::exists(candidate)) {
            return QFileInfo(candidate).absoluteFilePath();
        }
    }

    return QFileInfo(writableFallbackPath()).absoluteFilePath();
}

Info load()
{
    const Info defaults = defaultInfo();
    const QString path = versionFilePath();

    if (!QFileInfo::exists(path)) {
        save(defaults);
        setCurrent(defaults);
        return defaults;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        setCurrent(defaults);
        return defaults;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) {
        save(defaults);
        setCurrent(defaults);
        return defaults;
    }

    const QJsonObject root = document.object();
    Info info = defaults;
    info.applicationName = stringValue(root, "applicationName", defaults.applicationName);
    info.displayName = stringValue(root, "displayName", defaults.displayName);
    info.windowTitle = stringValue(root, "windowTitle", defaults.windowTitle);
    info.version = stringValue(root, "version", defaults.version);
    info.company = stringValue(root, "company", defaults.company);
    info.slogan = stringValue(root, "slogan", defaults.slogan);
    info.startupMessage = stringValue(root, "startupMessage", defaults.startupMessage);
    info.aboutDescription = stringValue(root, "aboutDescription", defaults.aboutDescription);
    info.showVersionInWindowTitle
        = root.value("showVersionInWindowTitle").toBool(defaults.showVersionInWindowTitle);

    setCurrent(info);
    return info;
}

bool save(const Info& info)
{
    const QString path = versionFilePath();
    const QFileInfo fileInfo(path);
    QDir().mkpath(fileInfo.absolutePath());

    QJsonObject root;
    root["applicationName"] = info.applicationName;
    root["displayName"] = info.displayName;
    root["windowTitle"] = info.windowTitle;
    root["version"] = info.version;
    root["company"] = info.company;
    root["slogan"] = info.slogan;
    root["startupMessage"] = info.startupMessage;
    root["aboutDescription"] = info.aboutDescription;
    root["showVersionInWindowTitle"] = info.showVersionInWindowTitle;

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        return false;
    }

    setCurrent(info);
    return true;
}

void setCurrent(const Info& info)
{
    currentStorage() = info;
}

const Info& current()
{
    return currentStorage();
}

QString mainWindowTitle()
{
    const auto& info = current();
    const QString baseTitle = info.windowTitle.isEmpty() ? info.displayName : info.windowTitle;
    if (!info.showVersionInWindowTitle || info.version.isEmpty()) {
        return baseTitle;
    }

    return QStringLiteral("%1 v%2").arg(baseTitle, info.version);
}

QString aboutTitle()
{
    const auto& info = current();
    const QString baseTitle = info.windowTitle.isEmpty() ? info.displayName : info.windowTitle;
    return QStringLiteral(u"\u5173\u4e8e %1").arg(baseTitle);
}

QString startupSubtitle()
{
    const auto& info = current();
    if (info.version.isEmpty()) {
        return info.startupMessage;
    }

    return info.startupMessage + info.version;
}

} // namespace AppVersion
