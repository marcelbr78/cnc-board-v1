#include "ProfileManager.h"
#include <QFile>
#include <QJsonDocument>
namespace cncboard {
QJsonObject ProfileManager::toJson(const QString& name,const BoardGeometry& b,const CuttingParameters& p){
    QJsonObject board; board["length"]=b.length; board["width"]=b.width; board["margin"]=b.margin; board["angleDeg"]=b.angleDeg;
    QJsonObject cut; cut["toolDiameter"]=p.toolDiameter; cut["layerDepth"]=p.layerDepth; cut["feed"]=p.feed; cut["plunge"]=p.plunge; cut["spindleRpm"]=p.spindleRpm; cut["safeZ"]=p.safeZ; cut["overlap"]=p.overlap; cut["maxDepth"]=p.maxDepth; cut["trajectoryType"]=trajectoryTypeName(p.trajectoryType);
    QJsonObject o; o["schema"]=1; o["name"]=name; o["component"]="não informado"; o["board"]=board; o["cut"]=cut; o["calibrationRequired"]=true; return o;
}
bool ProfileManager::save(const QString& path,const QString& name,const BoardGeometry& b,const CuttingParameters& p,QString* e){QFile f(path);if(!f.open(QIODevice::WriteOnly)){if(e)*e=f.errorString();return false;}f.write(QJsonDocument(toJson(name,b,p)).toJson(QJsonDocument::Indented));return true;}
bool ProfileManager::load(const QString& path,QString* name,BoardGeometry* b,CuttingParameters* p,QString* e){QFile f(path);if(!f.open(QIODevice::ReadOnly)){if(e)*e=f.errorString();return false;}QJsonParseError pe;auto o=QJsonDocument::fromJson(f.readAll(),&pe).object();if(pe.error!=QJsonParseError::NoError||o.value("schema").toInt()!=1){if(e)*e="Perfil inválido ou versão não suportada.";return false;}if(name)*name=o.value("name").toString();auto bo=o.value("board").toObject();b->length=bo.value("length").toDouble();b->width=bo.value("width").toDouble();b->margin=bo.value("margin").toDouble();b->angleDeg=bo.value("angleDeg").toDouble();auto co=o.value("cut").toObject();p->toolDiameter=co.value("toolDiameter").toDouble();p->layerDepth=co.value("layerDepth").toDouble();p->feed=co.value("feed").toDouble();p->plunge=co.value("plunge").toDouble();p->spindleRpm=co.value("spindleRpm").toDouble(15000);p->safeZ=co.value("safeZ").toDouble();p->overlap=co.value("overlap").toDouble();p->maxDepth=co.value("maxDepth").toDouble();p->trajectoryType=co.value("trajectoryType").toString()=="Contorno"?TrajectoryType::Contour:TrajectoryType::RasterZigZag;return true;}
}
