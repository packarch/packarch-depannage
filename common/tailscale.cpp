#include "tailscale.hpp"

#include <QJsonDocument>
#include <QProcess>

using namespace Qt::StringLiterals;

namespace tailscale {

std::optional<QJsonObject> status(const QString& socket) {
    QProcess process;
    process.setStandardErrorFile(QProcess::nullDevice());
    QStringList args{u"status"_s, u"--json"_s};
    if (!socket.isEmpty())
        args.prepend(u"--socket="_s + socket);
    process.start(u"tailscale"_s, args);
    if (!process.waitForFinished(10000)) {
        process.kill();
        process.waitForFinished(1000);
        return std::nullopt;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(process.readAllStandardOutput());
    if (!doc.isObject())
        return std::nullopt;
    return doc.object();
}

}  // namespace tailscale
