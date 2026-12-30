#include "ToolpathView.h"
#include <QPainter>
#include <QtMath>

namespace cncboard {
ToolpathView::ToolpathView(QWidget* parent):QWidget(parent),m_reference(":/assets/panel-reference.png"){setMinimumSize(520,470);setAutoFillBackground(false);}
void ToolpathView::setToolpath(const Toolpath& path){m_path=path;update();}
void ToolpathView::setMode(const QString& mode){m_mode=mode;update();}

void ToolpathView::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);p.fillRect(rect(),QColor("#080d10"));
    const QRectF area=rect().adjusted(14,14,-14,-14);p.setPen(QPen(QColor("#152126"),1));
    if(m_mode=="3D" && !m_reference.isNull()){
        const QRect crop(495,145,655,450);p.drawPixmap(area.toRect(),m_reference,crop);return;
    }
    for(int x=0;x<12;++x)p.drawLine(area.left()+x*area.width()/12,area.top(),area.left()+x*area.width()/12,area.bottom());
    for(int y=0;y<9;++y)p.drawLine(area.left(),area.top()+y*area.height()/9,area.right(),area.top()+y*area.height()/9);
    if(m_mode=="Superior"||m_mode=="Trajetória"){
        p.setPen(QPen(QColor("#00ee32"),2));
        if(m_path.points.size()>1){double minx=1e9,maxx=-1e9,miny=1e9,maxy=-1e9;for(const auto& v:m_path.points){minx=qMin(minx,v.x);maxx=qMax(maxx,v.x);miny=qMin(miny,v.y);maxy=qMax(maxy,v.y);}QPointF last;bool first=true;double scale=qMin((area.width()-50)/(maxx-minx+1e-6),(area.height()-60)/(maxy-miny+1e-6));for(const auto& v:m_path.points){QPointF pt(area.left()+25+(v.x-minx)*scale,area.bottom()-30-(v.y-miny)*scale);if(!first)p.drawLine(last,pt);last=pt;first=false;}}
        p.setPen(QColor("#a9b7bc"));p.drawText(area.adjusted(16,16,-16,-16),Qt::AlignTop|Qt::AlignLeft,m_mode=="Trajetória"?"TRAJETÓRIA DA FERRAMENTA":"VISTA SUPERIOR");return;
    }
    const QPointF center(area.center().x(),area.center().y()+30), ex(1.0,-0.45), ey(-0.82,-0.35), ez(0,-1.0);const double sx=qMin(area.width()/18.0,area.height()/13.0);
    auto iso=[&](double x,double y,double z){return center+QPointF((x*ex.x()+y*ey.x())*sx,(x*ex.y()+y*ey.y()-z)*sx);};
    auto board=[&](double z,double lift,const QColor& fill,const QColor& line){QPolygonF poly;for(const auto& v:{QPointF(0,0),QPointF(12,0),QPointF(12,9),QPointF(0,9)})poly<<iso(v.x(),v.y(),z)+QPointF(0,lift);p.setBrush(fill);p.setPen(QPen(line,1));p.drawPolygon(poly);};
    board(0,0,QColor("#172127"),QColor("#29414a"));
    for(int i=0;i<6;++i){double z=0.75+i*.20;QPolygonF cpu;for(const auto& v:{QPointF(2,1.5),QPointF(10,1.5),QPointF(10,7.5),QPointF(2,7.5)})cpu<<iso(v.x(),v.y(),z);p.setBrush(i==5?QColor(0,238,50,95):QColor(95,150,155,45));p.setPen(QPen(i==5?QColor("#00ef32"):QColor("#7e9fa4"),i==5?2:1));p.drawPolygon(cpu);}
    p.setPen(QColor("#e3eef0"));p.setFont(QFont("Sans",15,QFont::Bold));p.drawText(QRectF(center.x()-90,center.y()-35,180,32),Qt::AlignCenter,"CPU");p.setFont(QFont("Sans",10));p.drawText(QRectF(center.x()-120,center.y()+6,240,25),Qt::AlignCenter,"representação geométrica");
    p.setPen(QPen(QColor("#ff3645"),3));p.drawLine(center,center+QPointF(95,0));p.setPen(QColor("#ff3645"));p.drawText(center+QPointF(100,4),"X");p.setPen(QPen(QColor("#00ff38"),3));p.drawLine(center,center+QPointF(-70,-35));p.setPen(QColor("#00ff38"));p.drawText(center+QPointF(-86,-38),"Y");p.setPen(QPen(QColor("#179bff"),3));p.drawLine(center,center+QPointF(0,-75));p.setPen(QColor("#179bff"));p.drawText(center+QPointF(-6,-80),"Z");
    if(m_path.valid){p.setPen(QPen(QColor("#00ff38"),2));for(int i=1;i<m_path.points.size();++i){const auto&a=m_path.points[i-1],b=m_path.points[i];p.drawLine(iso(a.x/10.0,a.y/10.0,1.1),iso(b.x/10.0,b.y/10.0,1.1));}}
}
}
