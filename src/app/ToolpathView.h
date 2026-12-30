#pragma once
#include <QWidget>
#include "core/ToolpathGenerator.h"
namespace cncboard { class ToolpathView:public QWidget { public: explicit ToolpathView(QWidget* p=nullptr); void setToolpath(const Toolpath&); protected: void paintEvent(QPaintEvent*)override; private: Toolpath m_path; }; }
