# Passive timing experiment, not a production build or WCET qualification.
include("${CMAKE_CURRENT_LIST_DIR}/e62_sc5_coast_phase_admission.cmake")
list(APPEND AM13E_BOARD_BOARD_DEFINITIONS AM13E_SIM_ONLY_EXECUTION_TRACE=1)
