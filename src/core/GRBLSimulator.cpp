#include "GRBLSimulator.h"
namespace cncboard {
QString GRBLSimulator::connect(){m_connected=true;m_state="Idle (SIMULAÇÃO)";return "Grbl 1.1h ['$' for help] [SIMULAÇÃO]";}
QString GRBLSimulator::disconnect(){m_connected=false;m_state="Offline";return "Desconectado";}
QString GRBLSimulator::query(const QString& command) const { if(!m_connected)return "error: desconectado"; if(command=="?")return "<Idle|MPos:0.000,0.000,0.000|FS:0,0>"; if(command=="$G")return "[GC:G0 G54 G17 G21 G90 G94 M5 M9 T0 F0 S0]"; if(command=="$I")return "[VER:1.1h:SIM]"; return "ok"; }
QString GRBLSimulator::send(const QString& line){if(!m_connected)return "error: desconectado"; if(line.contains("M3",Qt::CaseInsensitive))return "bloqueado: spindle deve ser acionado pelo operador"; m_state="Run (SIMULAÇÃO)";m_state="Idle (SIMULAÇÃO)";return "ok";}
}
