#include "periodics/powermanager.hpp"

#define seconds_in_h 3600
#define battery_mAmps 6000
#define battery_cells 2
#define battery_maxVoltage (4200 * battery_cells)
#define battery_shutdownVoltage 7000
#define battery_shutdownWarning 7200
#define _22_chars 22
#define _1_char 1
#define scale_factor 1000
#define counter_target 250
#define counter_shutdown 15

namespace periodics
{
    CPowermanager::CPowermanager(
        std::chrono::milliseconds f_period,
        brain::CKlmanager& f_CKlmanager,
        UnbufferedSerial& f_serial,
        periodics::CTotalVoltage& f_totalVoltage,
        periodics::CInstantConsumption& f_instantConsumption,
        periodics::CAlerts& f_alerts
    )
    : utils::CTask(f_period)
    , m_CKlmanager(f_CKlmanager)
    , m_serial(f_serial)
    , m_totalVoltage(f_totalVoltage)
    , m_instantConsumption(f_instantConsumption)
    , m_alerts(f_alerts)
    , m_period((uint16_t)(f_period.count()))
    , m_warningCounter(0)
    , m_shutdownCounter(0)
    {
    }

    CPowermanager::~CPowermanager()
    {
    };

    void CPowermanager::_run()
    {
        // m_totalVoltage.void_TotalSafetyMeasure();
        m_instantConsumption.void_InstantSafetyMeasure(m_period);
        bool_globalsV_ShuttedDown = false;
    }

}; // namespace periodics