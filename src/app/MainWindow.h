#pragma once
#include <QMainWindow>
#include "core/GeometryEngine.h"
#include "core/ToolpathGenerator.h"
#include "core/GRBLSimulator.h"
#include "core/LayerController.h"
#include "ToolpathView.h"
class QLabel; class QDoubleSpinBox; class QPushButton; class QComboBox;
namespace cncboard { class MainWindow:public QMainWindow { public: MainWindow(); private: void connectMachine(); void simulateLayer(); void executeLayer(); void saveProfile(); void openProfile(); void showManual(); void buildUi(); void setStatus(const QString&, const QColor& color=QColor("#43d17a")); GeometryEngine m_geo; ToolpathView* m_view=nullptr; QLabel* m_state=nullptr; QLabel* m_depth=nullptr; QDoubleSpinBox* m_toolDiameter=nullptr; QDoubleSpinBox* m_feed=nullptr; QDoubleSpinBox* m_plunge=nullptr; QDoubleSpinBox* m_spindle=nullptr; QDoubleSpinBox* m_layer=nullptr; QDoubleSpinBox* m_max=nullptr; QComboBox* m_trajectory=nullptr; QPushButton* m_simulate=nullptr; QPushButton* m_execute=nullptr; GRBLSimulator m_sim; LayerController m_layers; BoardGeometry m_board; CuttingParameters m_cut; Plane m_plane; QString m_profileName="Perfil novo"; }; }
