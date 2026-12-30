#pragma once
#include "GeometryEngine.h"
#include <QStringList>

namespace cncboard {
enum class TrajectoryType { RasterZigZag, Contour };
QString trajectoryTypeName(TrajectoryType type);
struct CuttingParameters { double toolDiameter=1, layerDepth=0.05, feed=800, plunge=200, spindleRpm=15000, safeZ=3, overlap=0.5, maxDepth=0.5; TrajectoryType trajectoryType=TrajectoryType::RasterZigZag; };
struct Toolpath { QVector<MachinePoint> points; QStringList gcode; QString error; bool valid=false; };
class ToolpathGenerator {
public: static Toolpath raster(const BoardGeometry&, const Plane&, const CuttingParameters&, double accumulatedDepth);
    static Toolpath generate(const BoardGeometry&, const Plane&, const CuttingParameters&, double accumulatedDepth);
};
}
