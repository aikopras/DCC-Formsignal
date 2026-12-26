//******************************************************************************************************
//
// File:      ticktable.cpp
// Author:    Aiko Pras
// History:   2026/08/18 V1.0 - Initial version
//
// To get a high-level understanding of what this table is supposed to do, see tick_table.h.
//
//******************************************************************************************************
#include "tickTable.h"
#include "hardware.h"                            // For the Monitor define

// The table itself. Filled by Curve, read by the stepGenerator (and thus by its ISR).
tickTableRow_t tickTable[SIZE_TICK_TABLE];


//******************************************************************************************************
//                                                 For debugging
//******************************************************************************************************
void printTickTable() {
  Monitor.println("Tick table:");
  Monitor.println("  index    tick   timer  action");
  for (uint8_t i = 0; i < SIZE_TICK_TABLE; i++) {
    Monitor.print("  "); Monitor.print(i);
    Monitor.print("\t"); Monitor.print(tickTable[i].tick);
    Monitor.print("\t"); Monitor.print(tickTable[i].timerValue);
    Monitor.print("\t"); Monitor.println(tickTable[i].direction);
    if ((i > 0) && (tickTable[i].tick == 0)) return;   // the terminator was printed
  };
}
