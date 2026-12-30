#include "ToolpathGenerator.h"
#include <QtMath>

namespace cncboard {
QString trajectoryTypeName(TrajectoryType type) {
    return type == TrajectoryType::RasterZigZag ? "Raster em zigue-zague" : "Contorno";
}

Toolpath ToolpathGenerator::raster(const BoardGeometry& b, const Plane& plane, const CuttingParameters& p, double accumulated) {
    Toolpath out; QString error;
    if (!GeometryEngine::validRectangle(b,p.toolDiameter,&error)) { out.error=error; return out; }
    if (p.layerDepth<=0 || p.maxDepth<=0 || accumulated+p.layerDepth>p.maxDepth+1e-9) { out.error="A camada ultrapassa o limite máximo autorizado."; return out; }
    const double radius=p.toolDiameter/2, step=p.toolDiameter*qBound(0.05,p.overlap,0.95);
    const double x0=b.margin+radius, x1=b.length-b.margin-radius, y0=b.margin+radius, y1=b.width-b.margin-radius;
    if (x1<=x0 || y1<=y0) { out.error="Área útil insuficiente para a ferramenta."; return out; }
    const double targetDepth=accumulated+p.layerDepth;
    bool reverse=false;
    for (double y=y0; y<=y1+1e-8; y+=step) {
        const double yy=qMin(y,y1); LocalPoint a{reverse?x1:x0,yy}, z{reverse?x0:x1,yy};
        for (const auto& lp : {a,z}) { auto m=GeometryEngine::toMachine(b,lp,GeometryEngine::planeZ(plane, b.origin.x,b.origin.y)-targetDepth); out.points.append(m); }
        reverse=!reverse;
    }
    out.gcode << "G21" << "G90" << QString("G0 Z%1").arg(p.safeZ,0,'f',3);
    if (out.points.isEmpty()) { out.error="Trajetória vazia."; return out; }
    const auto first=out.points.first(); out.gcode << QString("G0 X%1 Y%2").arg(first.x,0,'f',3).arg(first.y,0,'f',3);
    for (const auto& m : out.points) out.gcode << QString("G1 X%1 Y%2 Z%3 F%4").arg(m.x,0,'f',3).arg(m.y,0,'f',3).arg(m.z,0,'f',3).arg(p.feed,0,'f',1);
    out.gcode << QString("G0 Z%1").arg(p.safeZ,0,'f',3); out.valid=true; return out;
}

Toolpath ToolpathGenerator::generate(const BoardGeometry& b, const Plane& plane, const CuttingParameters& p, double accumulated) {
    if (p.trajectoryType == TrajectoryType::RasterZigZag) return raster(b, plane, p, accumulated);
    Toolpath out; QString error;
    if (!GeometryEngine::validRectangle(b,p.toolDiameter,&error)) { out.error=error; return out; }
    if (p.layerDepth<=0 || p.maxDepth<=0 || accumulated+p.layerDepth>p.maxDepth+1e-9) { out.error="A camada ultrapassa o limite máximo autorizado."; return out; }
    const double radius=p.toolDiameter/2, x0=b.margin+radius, x1=b.length-b.margin-radius, y0=b.margin+radius, y1=b.width-b.margin-radius;
    const double z=GeometryEngine::planeZ(plane,b.origin.x,b.origin.y)-(accumulated+p.layerDepth);
    for (const LocalPoint& lp : {LocalPoint{x0,y0},LocalPoint{x1,y0},LocalPoint{x1,y1},LocalPoint{x0,y1},LocalPoint{x0,y0}})
        out.points.append(GeometryEngine::toMachine(b,lp,z));
    out.gcode << "G21" << "G90" << QString("G0 Z%1").arg(p.safeZ,0,'f',3);
    const auto first=out.points.first(); out.gcode << QString("G0 X%1 Y%2").arg(first.x,0,'f',3).arg(first.y,0,'f',3);
    for (const auto& m : out.points) out.gcode << QString("G1 X%1 Y%2 Z%3 F%4").arg(m.x,0,'f',3).arg(m.y,0,'f',3).arg(m.z,0,'f',3).arg(p.feed,0,'f',1);
    out.gcode << QString("G0 Z%1").arg(p.safeZ,0,'f',3); out.valid=true; return out;
}
}
