#include <uf_ui.h>
#include "assembly.h"
#include "osnovanie.h"
#include "napravlyayushchaya.h"
#include "prizma_levaya.h"
#include "prizma_pravaya.h"
#include "vtulka.h"

void buildPrisposoblenie() {
    UF_UI_open_listing_window();
    UF_UI_write_listing_window("=== START BUILD Prisposoblenie.22.000 ===\n");

    buildOsnovanie();
    buildNapravlyayushchaya();
    buildPrizmaLevaya();
    buildPrizmaPravaya();
    buildVtulka();

    UF_UI_write_listing_window("=== END BUILD ===\n");
}