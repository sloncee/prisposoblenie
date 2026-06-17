#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "osnovanie.h"

static void makeOsnovanieHoles(tag_t body) {
    logMsg("Creating Osnovanie holes...");

    double dirDown[3] = { 0.0, 0.0, -1.0 };  
    double dirUp[3] = { 0.0, 0.0,  1.0 };  
    char sH[32], sD[32];

    {
        double centersY[2] = { 30.0, -30.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { 0.0, centersY[i], 1.0 };  
            d2s(sH, 32, 12.0);   
            d2s(sD, 32, 6.466);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirDown, &feat), ((void)0));
        }
    }

    {
        double centersX[2] = { 37.5, -37.5 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], 90.0, 1.0 };
            d2s(sH, 32, 10.0);   
            d2s(sD, 32, 4.773);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirDown, &feat), ((void)0));
        }
    }

    {
        double centersX[2] = { 30.0, -30.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], -90.0, 1.0 };
            d2s(sH, 32, 27.0);   
            d2s(sD, 32, 8.16);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirDown, &feat), ((void)0));
        }
    }

    {
        double centersX[2] = { 15.0, -15.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], -90.0, 1.0 };
            d2s(sH, 32, 27.0);
            d2s(sD, 32, 4.773);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirDown, &feat), ((void)0));
        }
    }

    {
        double centersX[2] = { 30.0, -30.0 };
        for (int i = 0; i < 2; i++) {
            double origin[3] = { centersX[i], -90.0, -26.0 };
            d2s(sH, 32, 7.0);    
            d2s(sD, 32, 16.0);
            tag_t feat = NULL_TAG;
            NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, origin, sH, sD,
                dirUp, &feat), ((void)0));
        }
    }

    logMsg("Osnovanie holes OK");
}

tag_t buildOsnovanie() {
    logMsg("Building Osnovanie...");

    double P1[3] = { 0.0,  105.0,    0.0 };
    double P2[3] = { 0.0,  105.0,  -25.0 };
    double P3[3] = { 0.0,   75.0,  -25.0 };
    double P4[3] = { 0.0,   75.0,  -10.0 };
    double P5[3] = { 0.0,  -75.0,  -10.0 };
    double P6[3] = { 0.0,  -75.0,  -25.0 };
    double P7[3] = { 0.0, -105.0,  -25.0 };
    double P8[3] = { 0.0, -105.0,    0.0 };

    UF_CURVE_line_t ln;
    memset(&ln, 0, sizeof(ln));
    tag_t lines[8];
    for (int i = 0; i < 8; i++) lines[i] = NULL_TAG;

    double* pts[9] = { P1, P2, P3, P4, P5, P6, P7, P8, P1 };
    for (int i = 0; i < 8; i++) {
        memcpy(ln.start_point, pts[i], sizeof(double[3]));
        memcpy(ln.end_point, pts[i + 1], sizeof(double[3]));
        NX_CHECK(UF_CURVE_create_line(&ln, &lines[i]), NULL_TAG);
    }

    uf_list_p_t curveList = NULL;
    NX_CHECK(UF_MODL_create_list(&curveList), NULL_TAG);
    for (int i = 0; i < 8; i++)
        NX_CHECK(UF_MODL_put_list_item(curveList, lines[i]), NULL_TAG);

    char tapang[8] = "0.0";
    char sStart[32], sEnd[32];
    d2s(sStart, 32, -OS_X_HALF);
    d2s(sEnd, 32, OS_X_HALF);
    char* limits[2] = { sStart, sEnd };

    double pt[3] = { 0.0, 0.0, 0.0 };
    double dir[3] = { 1.0, 0.0, 0.0 };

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
    for (int i = 0; i < 8; i++)
        if (lines[i] != NULL_TAG) UF_OBJ_delete_object(lines[i]);

    if (body != NULL_TAG) makeOsnovanieHoles(body);

    logMsg("Osnovanie OK");
    return body;
}