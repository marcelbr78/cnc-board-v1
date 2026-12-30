#include "GeometryEngine.h"
#include <QtMath>

namespace cncboard {

std::optional<Plane> GeometryEngine::fitPlane(const QVector<CalibrationPoint>& points, QString* error) {
    QVector<MachinePoint> p;
    for (const auto& point : points) if (point.recorded) p.append(point.machine);
    if (p.size() < 4) { if (error) *error = "São necessários quatro pontos de calibração."; return std::nullopt; }

    double sx=0, sy=0, sz=0, sxx=0, syy=0, sxy=0, sxz=0, syz=0;
    for (const auto& v : p) { sx+=v.x; sy+=v.y; sz+=v.z; sxx+=v.x*v.x; syy+=v.y*v.y; sxy+=v.x*v.y; sxz+=v.x*v.z; syz+=v.y*v.z; }
    double m[3][4] = {{sxx,sxy,sx,sxz},{sxy,syy,sy,syz},{sx,sy,double(p.size()),sz}};
    for (int col=0; col<3; ++col) {
        int pivot=col; for (int row=col+1; row<3; ++row) if (qAbs(m[row][col]) > qAbs(m[pivot][col])) pivot=row;
        if (qFuzzyIsNull(m[pivot][col])) { if (error) *error = "Os pontos não definem um plano estável."; return std::nullopt; }
        for (int k=col; k<4; ++k) std::swap(m[col][k], m[pivot][k]);
        const double divisor=m[col][col]; for (int k=col; k<4; ++k) m[col][k]/=divisor;
        for (int row=0; row<3; ++row) if (row != col) { const double factor=m[row][col]; for (int k=col; k<4; ++k) m[row][k]-=factor*m[col][k]; }
    }
    Plane plane{m[0][3],m[1][3],m[2][3],0};
    double sum=0; for (const auto& v : p) { const double d=v.z-planeZ(plane,v.x,v.y); sum+=d*d; }
    plane.residual=qSqrt(sum/p.size()); return plane;
}

double GeometryEngine::planeZ(const Plane& plane, double x, double y) { return plane.a*x + plane.b*y + plane.c; }

MachinePoint GeometryEngine::toMachine(const BoardGeometry& board, LocalPoint local, double z) {
    const double r=qDegreesToRadians(board.angleDeg), c=qCos(r), s=qSin(r);
    return {board.origin.x + local.x*c - local.y*s, board.origin.y + local.x*s + local.y*c, z};
}

bool GeometryEngine::validRectangle(const BoardGeometry& board, double toolDiameter, QString* error) {
    if (board.length <= 0 || board.width <= 0) { if (error) *error="Dimensões devem ser positivas."; return false; }
    if (board.margin < 0 || toolDiameter <= 0) { if (error) *error="Margem e diâmetro da ferramenta devem ser positivos."; return false; }
    if (2*board.margin + toolDiameter >= qMin(board.length, board.width)) { if (error) *error="A ferramenta não cabe na área autorizada."; return false; }
    return true;
}
}
