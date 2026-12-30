#include "LayerController.h"
namespace cncboard { bool LayerController::canExecute(double next,double max,QString* reason)const{if(next<=0||max<=0||m_accumulated+next>max+1e-9){if(reason)*reason="Profundidade excede o limite autorizado.";return false;}return true;} }
