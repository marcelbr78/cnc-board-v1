#pragma once
#include <QWidget>
#include <QPixmap>
#include "core/ToolpathGenerator.h"

namespace cncboard {
class ToolpathView : public QWidget {
public:
    explicit ToolpathView(QWidget* parent=nullptr);
    void setToolpath(const Toolpath& path);
    void setMode(const QString& mode);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    Toolpath m_path;
    QString m_mode="3D";
    QPixmap m_reference;
};
}
