#include <uf_modl.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "vtulka.h"

tag_t buildVtulka() {
    logMsg("Building Vtulka...");

    double origin[3] = { 0.0, -VT_Y_HALF, VT_CENTER_Z };
    double dir[3] = { 0.0, 1.0, 0.0 };

    char sHeight[32], sDiamOut[32], sDiamIn[32];

    d2s(sHeight, 32, 2.0 * VT_Y_HALF);
    d2s(sDiamOut, 32, VT_OUTER_D);
    d2s(sDiamIn, 32, VT_INNER_D);

    tag_t outerCyl = NULL_TAG;
    NX_CHECK(UF_MODL_create_cyl1(UF_NULLSIGN, origin, sHeight,
        sDiamOut, dir, &outerCyl), NULL_TAG);

    tag_t innerCyl = NULL_TAG;
    NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sHeight,
        sDiamIn, dir, &innerCyl), NULL_TAG);

    logMsg("Vtulka OK");
    return outerCyl;
}