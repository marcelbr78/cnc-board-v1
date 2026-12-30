#pragma once
#include "ToolpathGenerator.h"
#include <QJsonObject>
#include <QString>
namespace cncboard { class ProfileManager { public: static QJsonObject toJson(const QString&,const BoardGeometry&,const CuttingParameters&); static bool save(const QString&,const QString&,const BoardGeometry&,const CuttingParameters&,QString*); static bool load(const QString&,QString*,BoardGeometry*,CuttingParameters*,QString*); }; }
