#pragma once

#include <QPointF>
#include <QVector>
#include <QString>
#include <optional>

namespace cncboard {

struct MachinePoint { double x = 0, y = 0, z = 0; };
struct LocalPoint { double x = 0, y = 0; };
struct Plane { double a = 0, b = 0, c = 0; double residual = 0; };
struct CalibrationPoint { MachinePoint machine; bool recorded = false; };
struct BoardGeometry { double length = 10, width = 10, margin = 0.5, angleDeg = 0; MachinePoint origin; };

class GeometryEngine {
public:
    static std::optional<Plane> fitPlane(const QVector<CalibrationPoint>& points, QString* error = nullptr);
    static double planeZ(const Plane& plane, double x, double y);
    static MachinePoint toMachine(const BoardGeometry& board, LocalPoint local, double z);
    static bool validRectangle(const BoardGeometry& board, double toolDiameter, QString* error = nullptr);
};

}
