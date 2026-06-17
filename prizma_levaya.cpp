#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "prizma_levaya.h"

static void makePrizmaLevayaHoles(tag_t body) {
    logMsg("Creating Prizma Levaya holes...");

    double dirUp[3] = { 0.0, 0.0, 1.0 };  
    char sH[32], sD[32];

    {
        double centersX[2] = { 30.0, -30.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], -90.0, 0.0 };
            d2s(sH, 32, 16.0);
            d2s(sD, 32, 8.16);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirUp, &feat), ((void)0));
        }
    }

    {
        double centersX[2] = { 15.0, -15.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], -90.0, 0.0 };
            d2s(sH, 32, 14.0);
            d2s(sD, 32, 4.773);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirUp, &feat), ((void)0));
        }
    }

    logMsg("Prizma Levaya holes OK");
}

tag_t buildPrizmaLevaya() {
    logMsg("Building Prizma Levaya...");

    double P01[3] = { 41.0, PL_Y_PLANE,  0.0 };
    double P02[3] = { 41.0, PL_Y_PLANE, 55.0 };
    double P03[3] = { 34.0, PL_Y_PLANE, 55.0 };
    double P04[3] = { 5.0, PL_Y_PLANE, 16.7 };
    double P05[3] = { 5.0, PL_Y_PLANE,  9.0 };
    double P06[3] = { -5.0, PL_Y_PLANE,  9.0 };
    double P07[3] = { -5.0, PL_Y_PLANE, 16.7 };
    double P08[3] = { -34.0, PL_Y_PLANE, 55.0 };
    double P09[3] = { -41.0, PL_Y_PLANE, 55.0 };
    double P10[3] = { -41.0, PL_Y_PLANE,  0.0 };

    const int N = 10;
    tag_t lines[10];
    for (int i = 0; i < N; i++) lines[i] = NULL_TAG;

    UF_CURVE_line_t ln;
    memset(&ln, 0, sizeof(ln));

    double* pts[11] = { P01, P02, P03, P04, P05, P06, P07, P08, P09, P10, P01 };
    for (int i = 0; i < N; i++) {
        memcpy(ln.start_point, pts[i], sizeof(double[3]));
        memcpy(ln.end_point, pts[i + 1], sizeof(double[3]));
        NX_CHECK(UF_CURVE_create_line(&ln, &lines[i]), NULL_TAG);
    }

    uf_list_p_t curveList = NULL;
    NX_CHECK(UF_MODL_create_list(&curveList), NULL_TAG);
    for (int i = 0; i < N; i++)
        NX_CHECK(UF_MODL_put_list_item(curveList, lines[i]), NULL_TAG);

    double pt[3] = { 0.0, PL_Y_PLANE, 0.0 };
    double dir[3] = { 0.0, 1.0, 0.0 };

    double offsetStart = PL_Y_START - PL_Y_PLANE;
    double offsetEnd = PL_Y_END - PL_Y_PLANE;
    char sStart[32], sEnd[32];
    d2s(sStart, 32, offsetStart);
    d2s(sEnd, 32, offsetEnd);
    char* limits[2] = { sStart, sEnd };
    char tapang[8] = "0.0";

    uf_list_p_t featList = NULL;
    NX_CHECK(UF_MODL_create_extruded(curveList, tapang, limits,
        pt, dir, UF_NULLSIGN, &featList), NULL_TAG);

    tag_t featTag = NULL_TAG;
    NX_CHECK(UF_MODL_ask_list_item(featList, 0, &featTag), NULL_TAG);
    tag_t body = NULL_TAG;
    if (featTag != NULL_TAG)
        UF_MODL_ask_feat_body(featTag, &body);

    UF_MODL_delete_list(&featList);
    UF_MODL_delete_list(&curveList);
    for (int i = 0; i < N; i++)
        if (lines[i] != NULL_TAG) UF_OBJ_delete_object(lines[i]);

    if (body != NULL_TAG) makePrizmaLevayaHoles(body);

    logMsg("Prizma Levaya OK");
    return body;
}