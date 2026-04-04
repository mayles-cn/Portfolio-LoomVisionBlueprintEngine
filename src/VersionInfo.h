#ifndef VERSIONINFO_H
#define VERSIONINFO_H

#include <QString>

namespace AppVersion {

struct Info {
    QString applicationName;
    QString displayName;
    QString windowTitle;
    QString version;
    QString company;
    QString slogan;
    QString startupMessage;
    QString aboutDescription;
    bool showVersionInWindowTitle = true;
};

Info defaultInfo();
QString versionFilePath();
Info load();
bool save(const Info& info);
void setCurrent(const Info& info);
const Info& current();
QString mainWindowTitle();
QString aboutTitle();
QString startupSubtitle();

} // namespace AppVersion

#endif // VERSIONINFO_H
