#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "napravlyayushchaya.h"

// ── Часть 1: плита с упрощёнными пазами ─────────────────────────────────
static tag_t buildNP_Part1() {
    logMsg("Building Napravlyayushchaya Part1...");

    double P01[3] = { 20.0,  40.0, NP1_Z_START };
    double P02[3] = { 20.0, -40.0, NP1_Z_START };
    double P03[3] = { 4.5, -40.0, NP1_Z_START };
    double P04[3] = { 4.5, -30.0, NP1_Z_START };
    double P05[3] = { -4.5, -30.0, NP1_Z_START };
    double P06[3] = { -4.5, -40.0, NP1_Z_START };
    double P07[3] = { -20.0, -40.0, NP1_Z_START };
    double P08[3] = { -20.0,  40.0, NP1_Z_START };
    double P09[3] = { -4.5,  40.0, NP1_Z_START };
    double P10[3] = { -4.5,  30.0, NP1_Z_START };
    double P11[3] = { 4.5,  30.0, NP1_Z_START };
    double P12[3] = { 4.5,  40.0, NP1_Z_START };

    const int N = 12;  // Количество линий
    tag_t lines[12] = { NULL_TAG };
    UF_CURVE_line_t ln = { 0 };

    double* pts[13] = {  // 13 точек (12 + замыкающая)
        P01, P02, P03, P04, P05, P06,
        P07, P08, P09, P10, P11, P12, P01
    };

    // Создаем линии через цикл (как в buildOsnovanie)
    for (int i = 0; i < N; i++) {
        memcpy(ln.start_point, pts[i], sizeof(double[3]));
        memcpy(ln.end_point, pts[i + 1], sizeof(double[3]));
        NX_CHECK(UF_CURVE_create_line(&ln, &lines[i]), NULL_TAG);
    }

    uf_list_p_t curveList = NULL;
    NX_CHECK(UF_MODL_create_list(&curveList), NULL_TAG);
    for (int i = 0; i < N; i++)
        NX_CHECK(UF_MODL_put_list_item(curveList, lines[i]), NULL_TAG);

    char tapang[8] = "0.0";
    char sStart[32], sEnd[32];
    d2s(sStart, 32, NP1_Z_START);
    d2s(sEnd, 32, NP1_Z_END);
    char* limits[2] = { sStart, sEnd };

    double pt[3] = { 0.0, 0.0, 0.0 };
    double dir[3] = { 0.0, 0.0, 1.0 };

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

    {
        double cyl_orig[3] = { 0.0, -30.0, NP1_Z_START - 1.0 };
        double cyl_dir[3] = { 0.0,  0.0,  1.0 };
        char sH[32], sD[32];
        d2s(sH, 32, NP1_Z_END + 2.0);
        d2s(sD, 32, NP1_CYL_D);
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, cyl_orig, sH, sD,
            cyl_dir, &feat), NULL_TAG);
    }
    {
        double cyl_orig[3] = { 0.0, 30.0, NP1_Z_START - 1.0 };
        double cyl_dir[3] = { 0.0,  0.0, 1.0 };
        char sH[32], sD[32];
        d2s(sH, 32, NP1_Z_END + 2.0);
        d2s(sD, 32, NP1_CYL_D);
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, cyl_orig, sH, sD,
            cyl_dir, &feat), NULL_TAG);
    }

    logMsg("NP Part1 OK");
    return body;
}

// ── Часть 2: прямоугольный шип ─────────────────────────────────
static tag_t buildNP_Part2() {
    logMsg("Building Napravlyayushchaya Part2...");

    double P1[3] = { 4.0,  20.0, NP2_Z_START };
    double P2[3] = { 4.0, -20.0, NP2_Z_START };
    double P3[3] = { -4.0, -20.0, NP2_Z_START };
    double P4[3] = { -4.0,  20.0, NP2_Z_START };

    UF_CURVE_line_t ln = { 0 };
    tag_t lines[4] = { NULL_TAG };

    double* pts[5] = { P1, P2, P3, P4, P1 };
    for (int i = 0; i < 4; i++) {
        memcpy(ln.start_point, pts[i], sizeof(double[3]));
        memcpy(ln.end_point, pts[i + 1], sizeof(double[3]));
        NX_CHECK(UF_CURVE_create_line(&ln, &lines[i]), NULL_TAG);
    }

    uf_list_p_t curveList = NULL;
    NX_CHECK(UF_MODL_create_list(&curveList), NULL_TAG);
    for (int i = 0; i < 4; i++)
        NX_CHECK(UF_MODL_put_list_item(curveList, lines[i]), NULL_TAG);

    double offsetStart = NP2_Z_START - NP2_Z_START;
    double offsetEnd = NP2_Z_END - NP2_Z_START;

    char sStart[32], sEnd[32];
    d2s(sStart, 32, offsetStart);
    d2s(sEnd, 32, offsetEnd);
    char* limits[2] = { sStart, sEnd };
    char tapang[8] = "0.0";

    double pt[3] = { 0.0, 0.0, NP2_Z_START };
    double dir[3] = { 0.0, 0.0, 1.0 };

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
    for (int i = 0; i < 4; i++)
        if (lines[i] != NULL_TAG) UF_OBJ_delete_object(lines[i]);

    logMsg("NP Part2 OK");
    return body;
}

// ── Главная функция ──────────────────────────────────────────────────────
tag_t buildNapravlyayushchaya() {
    tag_t part1 = buildNP_Part1();
    if (part1 == NULL_TAG) { logMsg("FAIL: NP Part1"); return NULL_TAG; }

    tag_t part2 = buildNP_Part2();
    if (part2 == NULL_TAG) { logMsg("FAIL: NP Part2"); return NULL_TAG; }

    NX_CHECK(UF_MODL_unite_bodies(part1, part2), NULL_TAG);

    logMsg("Napravlyayushchaya OK");
    return part1;
}