#pragma once
#include <QWidget>
#include <QPixmap>
#include <QTimer>
#include "core/ToolpathGenerator.h"

namespace cncboard {
class ToolpathView : public QWidget {
public:
    explicit ToolpathView(QWidget* parent=nullptr);
    void setToolpath(const Toolpath& path);
    void setMode(const QString& mode);
    void startSimulation();
    void stopSimulation();
    bool simulationRunning() const { return m_timer.isActive(); }
protected:
    void paintEvent(QPaintEvent*) override;
private:
    Toolpath m_path;
    QString m_mode="3D";
    QPixmap m_reference;
    QTimer m_timer;
    int m_currentPoint=-1;
};
}
