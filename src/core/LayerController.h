#pragma once
#include "ToolpathGenerator.h"
#include <QString>
namespace cncboard { class LayerController { public: bool canExecute(double next,double max,QString* reason=nullptr) const; void complete(double depth){m_accumulated+=depth;++m_layers;} double accumulated()const{return m_accumulated;} int layers()const{return m_layers;} private: double m_accumulated=0; int m_layers=0; }; }
