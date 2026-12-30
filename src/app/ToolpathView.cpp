#include "ToolpathView.h"
#include <QPainter>
#include <QtMath>

namespace cncboard {
ToolpathView::ToolpathView(QWidget* parent):QWidget(parent),m_reference(":/assets/cpu-board-3d.png"){
    setMinimumSize(520,470);setAutoFillBackground(false);m_timer.setInterval(45);
    QObject::connect(&m_timer,&QTimer::timeout,this,[this](){if(m_currentPoint<m_path.points.size()-1){++m_currentPoint;update();}else m_timer.stop();});
}
void ToolpathView::setToolpath(const Toolpath& path){m_path=path;m_currentPoint=-1;update();}
void ToolpathView::setMode(const QString& mode){m_mode=mode;update();}
void ToolpathView::startSimulation(){if(m_path.points.size()<2)return;m_currentPoint=0;m_timer.start();update();}
void ToolpathView::stopSimulation(){m_timer.stop();update();}

static QPointF mapTop(const QRectF& area,const QVector<MachinePoint>& pts,int index){
    if(pts.isEmpty())return area.center();double minx=1e9,maxx=-1e9,miny=1e9,maxy=-1e9;for(const auto&v:pts){minx=qMin(minx,v.x);maxx=qMax(maxx,v.x);miny=qMin(miny,v.y);maxy=qMax(maxy,v.y);}if(index<0)index=0;index=qMin(index,pts.size()-1);const auto&v=pts[index];const double scale=qMin((area.width()-50)/(maxx-minx+1e-6),(area.height()-60)/(maxy-miny+1e-6));return {area.left()+25+(v.x-minx)*scale,area.bottom()-30-(v.y-miny)*scale};
}
static QPointF mapReferenceCpu(const QRectF& area,const QVector<MachinePoint>& pts,int index){
    if(pts.isEmpty())return area.center();double minx=1e9,maxx=-1e9,miny=1e9,maxy=-1e9;for(const auto&v:pts){minx=qMin(minx,v.x);maxx=qMax(maxx,v.x);miny=qMin(miny,v.y);maxy=qMax(maxy,v.y);}index=qBound(0,index,pts.size()-1);const auto&v=pts[index];double u=(v.x-minx)/(maxx-minx+1e-9),w=(v.y-miny)/(maxy-miny+1e-9);
    const QPointF p00(283,284),p10(526,194),p11(341,77),p01(114,161);QPointF q=p00*(1-u)*(1-w)+p10*u*(1-w)+p11*u*w+p01*(1-u)*w;return area.topLeft()+QPointF(q.x()*area.width()/655.0,q.y()*area.height()/450.0);
}

void ToolpathView::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);p.fillRect(rect(),QColor("#080d10"));const QRectF area=rect().adjusted(14,14,-14,-14);
    if(m_mode=="3D" && !m_reference.isNull()){
        p.drawPixmap(area.toRect(),m_reference,m_reference.rect());
        if(m_path.points.size()>1){p.setPen(QPen(QColor(0,255,55,210),2));for(int i=1;i<m_path.points.size();++i){const QPointF a=mapReferenceCpu(area,m_path.points,i-1),b=mapReferenceCpu(area,m_path.points,i);p.drawLine(a,b);}if(m_currentPoint>=0){const QPointF tool=mapReferenceCpu(area,m_path.points,m_currentPoint);p.setBrush(QColor("#ff3948"));p.setPen(QPen(Qt::white,2));p.drawEllipse(tool,8,8);p.drawLine(tool+QPointF(-13,0),tool+QPointF(13,0));p.drawLine(tool+QPointF(0,-13),tool+QPointF(0,13));}}
        return;
    }
    p.setPen(QPen(QColor("#152126"),1));for(int x=0;x<12;++x)p.drawLine(area.left()+x*area.width()/12,area.top(),area.left()+x*area.width()/12,area.bottom());for(int y=0;y<9;++y)p.drawLine(area.left(),area.top()+y*area.height()/9,area.right(),area.top()+y*area.height()/9);
    if(m_mode=="Superior"||m_mode=="Trajetória"){
        if(m_path.points.size()>1){for(int i=1;i<m_path.points.size();++i){p.setPen(QPen(i<=m_currentPoint?QColor("#00ef38"):QColor("#496b57"),2));p.drawLine(mapTop(area,m_path.points,i-1),mapTop(area,m_path.points,i));}if(m_currentPoint>=0){const QPointF tool=mapTop(area,m_path.points,m_currentPoint);p.setBrush(QColor("#ff3948"));p.setPen(QPen(Qt::white,2));p.drawEllipse(tool,8,8);}}
        p.setPen(QColor("#a9b7bc"));p.drawText(area.adjusted(16,16,-16,-16),Qt::AlignTop|Qt::AlignLeft,m_mode=="Trajetória"?"TRAJETÓRIA DA FERRAMENTA":"VISTA SUPERIOR");return;
    }
    const QPointF center(area.center().x(),area.center().y()+30),ex(1.0,-.45),ey(-.82,-.35);const double sx=qMin(area.width()/18.0,area.height()/13.0);auto iso=[&](double x,double y,double z){return center+QPointF((x*ex.x()+y*ey.x())*sx,(x*ex.y()+y*ey.y()-z)*sx);};auto board=[&](double z,const QColor&fill,const QColor&line){QPolygonF poly;for(const auto&v:{QPointF(0,0),QPointF(12,0),QPointF(12,9),QPointF(0,9)})poly<<iso(v.x(),v.y(),z);p.setBrush(fill);p.setPen(QPen(line,1));p.drawPolygon(poly);};board(0,QColor("#172127"),QColor("#29414a"));for(int i=0;i<6;++i){const double z=.75+i*.20;QPolygonF cpu;for(const auto&v:{QPointF(2,1.5),QPointF(10,1.5),QPointF(10,7.5),QPointF(2,7.5)})cpu<<iso(v.x(),v.y(),z);p.setBrush(i==5?QColor(0,238,50,95):QColor(95,150,155,45));p.setPen(QPen(i==5?QColor("#00ef32"):QColor("#7e9fa4"),i==5?2:1));p.drawPolygon(cpu);}p.setPen(QColor("#e3eef0"));p.setFont(QFont("Sans",15,QFont::Bold));p.drawText(QRectF(center.x()-90,center.y()-35,180,32),Qt::AlignCenter,"CPU");p.setFont(QFont("Sans",10));p.drawText(QRectF(center.x()-120,center.y()+6,240,25),Qt::AlignCenter,"representação geométrica");
    p.setPen(QPen(QColor("#ff3645"),3));p.drawLine(center,center+QPointF(95,0));p.setPen(QColor("#ff3645"));p.drawText(center+QPointF(100,4),"X");p.setPen(QPen(QColor("#00ff38"),3));p.drawLine(center,center+QPointF(-70,-35));p.setPen(QColor("#00ff38"));p.drawText(center+QPointF(-86,-38),"Y");p.setPen(QPen(QColor("#179bff"),3));p.drawLine(center,center+QPointF(0,-75));p.setPen(QColor("#179bff"));p.drawText(center+QPointF(-6,-80),"Z");
}
}
