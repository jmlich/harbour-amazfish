#include "zepposhttpservice.h"

ZeppOsHttpService::ZeppOsHttpService(ZeppOSDevice* device)
    : AbstractZeppOsService(device, true)
{
    m_endpoint = 0x0001;
}

QString ZeppOsHttpService::name() const
{
    return "Http";
}

void ZeppOsHttpService::handlePayload(const QByteArray& payload)
{
    if (payload.size() < 2) {
        qDebug() << "HTTP payload is too short:" << payload.toHex();
        return;
    }

    switch (payload[0]) {
    case CMD_SIMPLE_REQUEST:
    case CMD_RAW_DOWNLOAD_REQUEST:
        // No request is supported yet. Without a reply the watch repeats the request every few seconds.
        replyNoInternet(payload[1]);
        return;
    }

    qDebug() << "Unexpected HTTP payload byte" << payload.toHex();
}

void ZeppOsHttpService::replyNoInternet(uint8_t requestId)
{
    qDebug() << Q_FUNC_INFO << requestId;

    QByteArray cmd;
    cmd += char(CMD_SIMPLE_RESPONSE);
    cmd += char(requestId);
    cmd += char(RESPONSE_NO_INTERNET);
    cmd += QByteArray(4, 0x00); // length of the response body

    write(cmd);
}
