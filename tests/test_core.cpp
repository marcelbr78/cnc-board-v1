#include <QtTest>
#include "core/GeometryEngine.h"
#include "core/ToolpathGenerator.h"
#include "core/LayerController.h"
#include "core/ProfileManager.h"
using namespace cncboard;
class CoreTests:public QObject{Q_OBJECT private slots:
void plane(){QVector<CalibrationPoint> p={{{0,0,1},true},{{10,0,2},true},{{10,10,4},true},{{0,10,3},true}};auto r=GeometryEngine::fitPlane(p);QVERIFY(r);QCOMPARE(qRound(GeometryEngine::planeZ(*r,5,5)*100),250);}
void rotation(){BoardGeometry b;b.origin={10,20,0};b.angleDeg=90;auto p=GeometryEngine::toMachine(b,{1,0},0);QCOMPARE(qRound(p.x*100),1000);QCOMPARE(qRound(p.y*100),2100);}
void pathAndLimit(){BoardGeometry b;b.length=10;b.width=10;CuttingParameters p;p.toolDiameter=1;p.layerDepth=.05;p.maxDepth=.1;Plane pl;auto a=ToolpathGenerator::raster(b,pl,p,0);QVERIFY(a.valid);auto z=ToolpathGenerator::raster(b,pl,p,.1);QVERIFY(!z.valid);}
void trajectoryTypes(){BoardGeometry b;CuttingParameters p;Plane pl;p.trajectoryType=TrajectoryType::Contour;auto path=ToolpathGenerator::generate(b,pl,p,0);QVERIFY(path.valid);QCOMPARE(path.points.size(),5);QCOMPARE(trajectoryTypeName(TrajectoryType::RasterZigZag),QString("Raster em zigue-zague"));}
void layerGate(){LayerController l;QString e;QVERIFY(l.canExecute(.05,.1,&e));l.complete(.05);QVERIFY(!l.canExecute(.06,.1,&e));QVERIFY(l.canExecute(.05,.1,&e));}
void profile(){QTemporaryDir d;QVERIFY(d.isValid());BoardGeometry b;CuttingParameters p;p.trajectoryType=TrajectoryType::Contour;QString e;auto path=d.filePath("p.json");QVERIFY(ProfileManager::save(path,"teste",b,p,&e));QString n;BoardGeometry b2;CuttingParameters p2;QVERIFY(ProfileManager::load(path,&n,&b2,&p2,&e));QCOMPARE(n,QString("teste"));QCOMPARE(p2.layerDepth,.05);QCOMPARE(p2.trajectoryType,TrajectoryType::Contour);}
};QTEST_MAIN(CoreTests)
#include "test_core.moc"
