#include "MainWindow.h"
#include "core/ProfileManager.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace cncboard {
static QDoubleSpinBox* spin(double value,double min,double max,QWidget* parent){auto* s=new QDoubleSpinBox(parent);s->setRange(min,max);s->setDecimals(3);s->setValue(value);return s;}
MainWindow::MainWindow(){setWindowTitle("CNC Board V1");resize(1400,820);m_board.length=10;m_board.width=10;m_board.margin=.5;m_cut.layerDepth=.05;m_cut.maxDepth=.5;m_plane={0,0,0,0};buildUi();}
void MainWindow::setStatus(const QString& s,const QColor& c){m_state->setText(s);m_state->setStyleSheet(QString("color:%1;font-weight:bold").arg(c.name()));}
void MainWindow::buildUi(){
    auto* root=new QWidget;auto* main=new QVBoxLayout(root);main->setContentsMargins(10,10,10,8);auto* top=new QHBoxLayout;auto* logo=new QLabel("CNC BOARD");logo->setObjectName("logo");top->addWidget(logo);top->addSpacing(25);top->addWidget(new QLabel("USB:"));top->addWidget(new QComboBox);auto* connectButton=new QPushButton("Conectar (simulação)");top->addWidget(connectButton);top->addStretch();m_state=new QLabel;top->addWidget(m_state);auto* open=new QPushButton("Abrir perfil");auto* save=new QPushButton("Salvar perfil");top->addWidget(open);top->addWidget(save);main->addLayout(top);
    auto* columns=new QHBoxLayout;auto* left=new QVBoxLayout;auto* cal=new QGroupBox("Calibração manual");auto* cf=new QFormLayout(cal);cf->addRow("P1–P4",new QLabel("aguardando pontos"));cf->addRow("Papel (mm)",spin(.1,.001,2,cal));cf->addRow("Nivelamento",new QLabel("não validado"));cf->addRow("Esquadrejamento",new QLabel("0,00°"));left->addWidget(cal);auto* safe=new QLabel("⚠ Spindle desligado. Operação supervisionada.\nNenhum movimento físico é enviado no modo atual.");safe->setWordWrap(true);safe->setStyleSheet("color:#e5b85c;padding:10px");left->addWidget(safe);left->addStretch();columns->addLayout(left,1);
    m_view=new ToolpathView;columns->addWidget(m_view,3);
    auto* right=new QVBoxLayout;auto* params=new QGroupBox("Parâmetros da camada");auto* pf=new QFormLayout(params);m_trajectory=new QComboBox(params);m_trajectory->addItem(trajectoryTypeName(TrajectoryType::RasterZigZag),static_cast<int>(TrajectoryType::RasterZigZag));m_trajectory->addItem(trajectoryTypeName(TrajectoryType::Contour),static_cast<int>(TrajectoryType::Contour));m_layer=spin(.05,.001,5,params);m_max=spin(.5,.001,20,params);pf->addRow("Tipo de trajetória",m_trajectory);pf->addRow("Profundidade/camada",m_layer);pf->addRow("Limite máximo",m_max);pf->addRow("Fresa (mm)",spin(1,.05,10,params));pf->addRow("Avanço (mm/min)",spin(20,.1,1000,params));pf->addRow("Altura segura",spin(3,.1,50,params));right->addWidget(params);
    auto* xyz=new QGroupBox("Posição / controle manual");auto* xf=new QFormLayout(xyz);xf->addRow("X",new QLabel("0,000 mm"));xf->addRow("Y",new QLabel("0,000 mm"));xf->addRow("Z",new QLabel("0,000 mm"));xf->addRow("Incremento",new QLabel("0,050 mm"));right->addWidget(xyz);right->addStretch();columns->addLayout(right,1);main->addLayout(columns,1);
    auto* bottom=new QHBoxLayout;auto* sim=new QPushButton("Simular percurso");m_execute=new QPushButton("Executar camada");m_execute->setEnabled(false);bottom->addWidget(sim);bottom->addWidget(m_execute);bottom->addWidget(new QPushButton("Pausar"));bottom->addWidget(new QPushButton("Parar"));bottom->addStretch();m_depth=new QLabel("Camadas: 0 | Acumulada: 0,000 mm");bottom->addWidget(m_depth);main->addLayout(bottom);setCentralWidget(root);setStatus("Offline — modo seguro",QColor("#e5b85c"));
    QObject::connect(connectButton,&QPushButton::clicked,this,&MainWindow::connectMachine);QObject::connect(sim,&QPushButton::clicked,this,&MainWindow::simulateLayer);QObject::connect(m_execute,&QPushButton::clicked,this,&MainWindow::executeLayer);QObject::connect(save,&QPushButton::clicked,this,&MainWindow::saveProfile);QObject::connect(open,&QPushButton::clicked,this,&MainWindow::openProfile);
}
void MainWindow::connectMachine(){if(m_sim.connected()){m_sim.disconnect();setStatus("Offline — modo seguro",QColor("#e5b85c"));}else{m_sim.connect();setStatus("Idle — SIMULAÇÃO",QColor("#43d17a"));}}
void MainWindow::simulateLayer(){m_cut.layerDepth=m_layer->value();m_cut.maxDepth=m_max->value();m_cut.trajectoryType=static_cast<TrajectoryType>(m_trajectory->currentData().toInt());QString e;auto pts=QVector<CalibrationPoint>{{{0,0,0},true},{{10,0,0},true},{{10,10,0},true},{{0,10,0},true}};auto pl=GeometryEngine::fitPlane(pts,&e);if(!pl){QMessageBox::warning(this,"Calibração",e);return;}m_plane=*pl;auto path=ToolpathGenerator::generate(m_board,m_plane,m_cut,m_layers.accumulated());if(!path.valid){QMessageBox::warning(this,"Trajetória bloqueada",path.error);return;}m_view->setToolpath(path);m_execute->setEnabled(true);setStatus(trajectoryTypeName(m_cut.trajectoryType)+" simulado — aguardando autorização",QColor("#43d17a"));}
void MainWindow::executeLayer(){if(QMessageBox::question(this,"Autorizar camada","Confirmar execução de uma única camada em modo SIMULAÇÃO?\nA próxima camada não será iniciada automaticamente.",QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;m_layers.complete(m_cut.layerDepth);m_execute->setEnabled(false);m_depth->setText(QString("Camadas: %1 | Acumulada: %2 mm").arg(m_layers.layers()).arg(m_layers.accumulated(),0,'f',3));setStatus("Camada concluída em simulação — inspeção necessária",QColor("#43d17a"));}
void MainWindow::saveProfile(){QString f=QFileDialog::getSaveFileName(this,"Salvar perfil",QString(),"Perfil CNC Board (*.json)");if(f.isEmpty())return;QString e;if(!ProfileManager::save(f,m_profileName,m_board,m_cut,&e))QMessageBox::critical(this,"Perfil",e);}
void MainWindow::openProfile(){QString f=QFileDialog::getOpenFileName(this,"Abrir perfil",QString(),"Perfil CNC Board (*.json)");if(f.isEmpty())return;QString e;if(!ProfileManager::load(f,&m_profileName,&m_board,&m_cut,&e))QMessageBox::critical(this,"Perfil",e);else{m_layer->setValue(m_cut.layerDepth);m_max->setValue(m_cut.maxDepth);m_trajectory->setCurrentIndex(m_trajectory->findData(static_cast<int>(m_cut.trajectoryType)));setStatus("Perfil aberto — recalibração obrigatória",QColor("#e5b85c"));}}
}
