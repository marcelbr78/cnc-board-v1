#pragma once
#include <QString>
#include <QStringList>

namespace cncboard {
class GRBLSimulator {
public:
    QString connect(); QString disconnect(); QString query(const QString& command) const;
    QString send(const QString& line); bool connected() const { return m_connected; }
    QString state() const { return m_state; }
private: bool m_connected=false; QString m_state="Offline";
};
}
