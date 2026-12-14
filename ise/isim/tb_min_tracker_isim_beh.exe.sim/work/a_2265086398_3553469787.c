/**********************************************************************/
/*   ____  ____                                                       */
/*  /   /\/   /                                                       */
/* /___/  \  /                                                        */
/* \   \   \/                                                       */
/*  \   \        Copyright (c) 2003-2009 Xilinx, Inc.                */
/*  /   /          All Right Reserved.                                 */
/* /---/   /\                                                         */
/* \   \  /  \                                                      */
/*  \___\/\___\                                                    */
/***********************************************************************/

/* This file is designed for use with ISim build 0x7708f090 */

#define XSI_HIDE_SYMBOL_SPEC true
#include "xsi.h"
#include <memory.h>
#ifdef __GNUC__
#include <stdlib.h>
#else
#include <malloc.h>
#define alloca _alloca
#endif
static const char *ng0 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/tb/tb_min_tracker.vhd";
extern char *IEEE_P_2592010699;
extern char *IEEE_P_1242562249;
extern char *STD_STANDARD;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
char *ieee_p_1242562249_sub_180853171_1035706684(char *, char *, int , int );
unsigned char ieee_p_2592010699_sub_1690584930_503743352(char *, unsigned char );
unsigned char ieee_p_2592010699_sub_1744673427_503743352(char *, char *, unsigned int , unsigned int );


static void work_a_2265086398_3553469787_p_0(char *t0)
{
    char *t1;
    char *t2;
    int64 t3;
    char *t4;
    unsigned char t5;
    unsigned char t6;
    char *t7;
    char *t8;
    char *t9;
    char *t10;
    char *t11;
    char *t12;

LAB0:    xsi_set_current_line(40, ng0);

LAB3:    t1 = (t0 + 2688U);
    t2 = *((char **)t1);
    t3 = *((int64 *)t2);
    t1 = (t0 + 1032U);
    t4 = *((char **)t1);
    t5 = *((unsigned char *)t4);
    t6 = ieee_p_2592010699_sub_1690584930_503743352(IEEE_P_2592010699, t5);
    t1 = (t0 + 4680);
    t7 = (t1 + 56U);
    t8 = *((char **)t7);
    t9 = (t8 + 56U);
    t10 = *((char **)t9);
    *((unsigned char *)t10) = t6;
    xsi_driver_first_trans_delta(t1, 0U, 1, t3);
    t11 = (t0 + 4680);
    xsi_driver_intertial_reject(t11, t3, t3);

LAB2:    t12 = (t0 + 4600);
    *((int *)t12) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

void work_a_2265086398_3553469787_sub_2033424711_826851393(char *t0, char *t1)
{
    char *t4;
    char *t5;
    char *t6;
    char *t7;
    char *t8;
    char *t9;
    char *t10;
    char *t11;
    char *t12;
    char *t13;
    char *t14;
    unsigned int t15;
    char *t16;
    char *t17;
    char *t18;
    char *t19;
    unsigned char t20;
    int64 t21;

LAB0:    t4 = (t0 + 992U);
    xsi_add_dynamic_wait(t1, t4, -1, -1);

LAB5:    t5 = (t1 + 224U);
    t5 = *((char **)t5);
    xsi_wp_set_status(t5, 1);
    t6 = (t1 + 88U);
    t7 = *((char **)t6);
    t8 = (t7 + 2480U);
    *((unsigned int *)t8) = 1U;
    t9 = (t1 + 88U);
    t10 = *((char **)t9);
    t11 = (t10 + 0U);
    getcontext(t11);
    t12 = (t1 + 88U);
    t13 = *((char **)t12);
    t14 = (t13 + 2480U);
    t15 = *((unsigned int *)t14);
    if (t15 == 1)
        goto LAB6;

LAB7:    t16 = (t1 + 88U);
    t17 = *((char **)t16);
    t18 = (t17 + 2480U);
    *((unsigned int *)t18) = 3U;

LAB3:
LAB4:    t19 = (t0 + 992U);
    t20 = ieee_p_2592010699_sub_1744673427_503743352(IEEE_P_2592010699, t19, 0U, 0U);
    if (t20 == 1)
        goto LAB2;
    else
        goto LAB5;

LAB2:    xsi_remove_dynamic_wait(t1, t4);
    t21 = (1 * 1000LL);
    xsi_process_wait(t1, t21);

LAB11:    t4 = (t1 + 88U);
    t5 = *((char **)t4);
    t6 = (t5 + 2480U);
    *((unsigned int *)t6) = 1U;
    t7 = (t1 + 88U);
    t8 = *((char **)t7);
    t9 = (t8 + 0U);
    getcontext(t9);
    t10 = (t1 + 88U);
    t11 = *((char **)t10);
    t12 = (t11 + 2480U);
    t15 = *((unsigned int *)t12);
    if (t15 == 1)
        goto LAB12;

LAB13:    t13 = (t1 + 88U);
    t14 = *((char **)t13);
    t16 = (t14 + 2480U);
    *((unsigned int *)t16) = 3U;

LAB9:
LAB10:
LAB8:
LAB1:    return;
LAB6:    xsi_saveStackAndSuspend(t1);
    goto LAB7;

LAB12:    xsi_saveStackAndSuspend(t1);
    goto LAB13;

}

void work_a_2265086398_3553469787_sub_2860728892_826851393(char *t0, char *t1, int t2, int t3, unsigned char t4, unsigned char t5, char *t6, char *t7)
{
    char t9[32];
    char t17[16];
    char t36[16];
    char t37[16];
    char t39[16];
    char t42[16];
    char t48[16];
    char t53[16];
    char t55[16];
    char t58[16];
    char t64[16];
    char t69[16];
    char t71[16];
    char t75[16];
    char t81[16];
    char t86[16];
    char t88[16];
    char t92[16];
    char t98[16];
    char *t10;
    char *t11;
    char *t12;
    char *t13;
    char *t14;
    unsigned char t15;
    char *t16;
    char *t18;
    char *t19;
    char *t20;
    char *t21;
    char *t22;
    char *t23;
    char *t24;
    char *t25;
    unsigned int t26;
    int t27;
    int t28;
    unsigned char t29;
    unsigned char t30;
    int t31;
    int t32;
    int t33;
    int t34;
    char *t35;
    char *t38;
    char *t40;
    char *t41;
    char *t43;
    char *t44;
    char *t45;
    char *t46;
    char *t47;
    char *t49;
    char *t50;
    char *t52;
    char *t54;
    char *t56;
    char *t57;
    char *t59;
    char *t60;
    char *t61;
    char *t62;
    char *t63;
    char *t65;
    char *t66;
    char *t68;
    char *t70;
    char *t72;
    char *t73;
    int t74;
    char *t76;
    char *t77;
    int t78;
    char *t79;
    char *t80;
    char *t82;
    char *t83;
    char *t85;
    char *t87;
    char *t89;
    char *t90;
    int t91;
    char *t93;
    char *t94;
    int t95;
    char *t96;
    char *t97;
    char *t99;
    char *t100;
    unsigned int t101;
    unsigned int t102;
    char *t103;
    unsigned int t104;
    unsigned int t105;
    unsigned int t106;
    char *t107;
    unsigned int t108;
    unsigned int t109;
    unsigned int t110;
    char *t111;
    unsigned int t112;
    unsigned int t113;
    unsigned int t114;
    char *t115;
    unsigned int t116;
    unsigned int t117;

LAB0:    t10 = (t9 + 4U);
    *((int *)t10) = t2;
    t11 = (t9 + 8U);
    *((int *)t11) = t3;
    t12 = (t9 + 12U);
    *((unsigned char *)t12) = t4;
    t13 = (t9 + 13U);
    *((unsigned char *)t13) = t5;
    t14 = (t9 + 14U);
    t15 = (t6 != 0);
    if (t15 == 1)
        goto LAB3;

LAB2:    t16 = (t9 + 22U);
    *((char **)t16) = t7;
    t18 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t17, t2, 16);
    t19 = (t0 + 4936);
    t20 = (t19 + 56U);
    t21 = *((char **)t20);
    t22 = (t21 + 56U);
    t23 = *((char **)t22);
    t24 = (t0 + 7820U);
    t25 = (t24 + 12U);
    t26 = *((unsigned int *)t25);
    t26 = (t26 * 1U);
    memcpy(t23, t18, t26);
    xsi_driver_first_trans_fast(t19);
    t18 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t17, t3, 6);
    t19 = (t0 + 5000);
    t20 = (t19 + 56U);
    t21 = *((char **)t20);
    t22 = (t21 + 56U);
    t23 = *((char **)t22);
    t24 = (t0 + 7836U);
    t25 = (t24 + 12U);
    t26 = *((unsigned int *)t25);
    t26 = (t26 * 1U);
    memcpy(t23, t18, t26);
    xsi_driver_first_trans_fast(t19);
    t18 = (t0 + 4872);
    t19 = (t18 + 56U);
    t20 = *((char **)t19);
    t21 = (t20 + 56U);
    t22 = *((char **)t21);
    *((unsigned char *)t22) = t4;
    xsi_driver_first_trans_fast(t18);
    t18 = (t0 + 4808);
    t19 = (t18 + 56U);
    t20 = *((char **)t19);
    t21 = (t20 + 56U);
    t22 = *((char **)t21);
    *((unsigned char *)t22) = t5;
    xsi_driver_first_trans_fast(t18);
    work_a_2265086398_3553469787_sub_2033424711_826851393(t0, t1);
    t15 = (t5 == (unsigned char)3);
    if (t15 != 0)
        goto LAB4;

LAB6:    t29 = (t4 == (unsigned char)3);
    if (t29 == 1)
        goto LAB9;

LAB10:    t15 = (unsigned char)0;

LAB11:    if (t15 != 0)
        goto LAB7;

LAB8:
LAB5:    t18 = (t0 + 1992U);
    t19 = *((char **)t18);
    t18 = (t0 + 7852U);
    t27 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t19, t18);
    t20 = (t0 + 2808U);
    t21 = *((char **)t20);
    t28 = *((int *)t21);
    t29 = (t27 != t28);
    if (t29 == 1)
        goto LAB15;

LAB16:    t20 = (t0 + 2152U);
    t22 = *((char **)t20);
    t20 = (t0 + 7868U);
    t31 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t22, t20);
    t23 = (t0 + 2928U);
    t24 = *((char **)t23);
    t32 = *((int *)t24);
    t30 = (t31 != t32);
    t15 = t30;

LAB17:    if (t15 != 0)
        goto LAB12;

LAB14:
LAB13:
LAB1:    return;
LAB3:    *((char **)t14) = t6;
    goto LAB2;

LAB4:    t27 = xsi_vhdl_pow(2, 16);
    t28 = (t27 - 1);
    t18 = (t0 + 2808U);
    t19 = *((char **)t18);
    t18 = (t19 + 0);
    *((int *)t18) = t28;
    t18 = (t0 + 2928U);
    t19 = *((char **)t18);
    t18 = (t19 + 0);
    *((int *)t18) = 0;
    goto LAB5;

LAB7:    t18 = (t0 + 2808U);
    t20 = *((char **)t18);
    t18 = (t20 + 0);
    *((int *)t18) = t2;
    t18 = (t0 + 2928U);
    t19 = *((char **)t18);
    t18 = (t19 + 0);
    *((int *)t18) = t3;
    goto LAB5;

LAB9:    t18 = (t0 + 2808U);
    t19 = *((char **)t18);
    t27 = *((int *)t19);
    t30 = (t2 < t27);
    t15 = t30;
    goto LAB11;

LAB12:    t23 = (t0 + 3048U);
    t25 = *((char **)t23);
    t33 = *((int *)t25);
    t34 = (t33 + 1);
    t23 = (t0 + 3048U);
    t35 = *((char **)t23);
    t23 = (t35 + 0);
    *((int *)t23) = t34;
    t18 = (t0 + 3048U);
    t19 = *((char **)t18);
    t27 = *((int *)t19);
    t15 = (t27 <= 8);
    if (t15 != 0)
        goto LAB18;

LAB20:
LAB19:    goto LAB13;

LAB15:    t15 = (unsigned char)1;
    goto LAB17;

LAB18:    t18 = (t0 + 7968);
    t22 = ((STD_STANDARD) + 1008);
    t23 = (t36 + 0U);
    t24 = (t23 + 0U);
    *((int *)t24) = 1;
    t24 = (t23 + 4U);
    *((int *)t24) = 6;
    t24 = (t23 + 8U);
    *((int *)t24) = 1;
    t28 = (6 - 1);
    t26 = (t28 * 1);
    t26 = (t26 + 1);
    t24 = (t23 + 12U);
    *((unsigned int *)t24) = t26;
    t21 = xsi_base_array_concat(t21, t17, t22, (char)97, t18, t36, (char)97, t6, t7, (char)101);
    t24 = (t0 + 7974);
    t38 = ((STD_STANDARD) + 1008);
    t40 = (t39 + 0U);
    t41 = (t40 + 0U);
    *((int *)t41) = 1;
    t41 = (t40 + 4U);
    *((int *)t41) = 9;
    t41 = (t40 + 8U);
    *((int *)t41) = 1;
    t31 = (9 - 1);
    t26 = (t31 * 1);
    t26 = (t26 + 1);
    t41 = (t40 + 12U);
    *((unsigned int *)t41) = t26;
    t35 = xsi_base_array_concat(t35, t37, t38, (char)97, t21, t17, (char)97, t24, t39, (char)101);
    t41 = ((STD_STANDARD) + 384);
    t43 = (t0 + 1992U);
    t44 = *((char **)t43);
    t43 = (t0 + 7852U);
    t32 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t44, t43);
    t45 = xsi_int_to_mem(t32);
    t46 = xsi_string_variable_get_image(t42, t41, t45);
    t49 = ((STD_STANDARD) + 1008);
    t47 = xsi_base_array_concat(t47, t48, t49, (char)97, t35, t37, (char)97, t46, t42, (char)101);
    t50 = (t0 + 7983);
    t54 = ((STD_STANDARD) + 1008);
    t56 = (t55 + 0U);
    t57 = (t56 + 0U);
    *((int *)t57) = 1;
    t57 = (t56 + 4U);
    *((int *)t57) = 5;
    t57 = (t56 + 8U);
    *((int *)t57) = 1;
    t33 = (5 - 1);
    t26 = (t33 * 1);
    t26 = (t26 + 1);
    t57 = (t56 + 12U);
    *((unsigned int *)t57) = t26;
    t52 = xsi_base_array_concat(t52, t53, t54, (char)97, t47, t48, (char)97, t50, t55, (char)101);
    t57 = ((STD_STANDARD) + 384);
    t59 = (t0 + 2152U);
    t60 = *((char **)t59);
    t59 = (t0 + 7868U);
    t34 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t60, t59);
    t61 = xsi_int_to_mem(t34);
    t62 = xsi_string_variable_get_image(t58, t57, t61);
    t65 = ((STD_STANDARD) + 1008);
    t63 = xsi_base_array_concat(t63, t64, t65, (char)97, t52, t53, (char)97, t62, t58, (char)101);
    t66 = (t0 + 7988);
    t70 = ((STD_STANDARD) + 1008);
    t72 = (t71 + 0U);
    t73 = (t72 + 0U);
    *((int *)t73) = 1;
    t73 = (t72 + 4U);
    *((int *)t73) = 15;
    t73 = (t72 + 8U);
    *((int *)t73) = 1;
    t74 = (15 - 1);
    t26 = (t74 * 1);
    t26 = (t26 + 1);
    t73 = (t72 + 12U);
    *((unsigned int *)t73) = t26;
    t68 = xsi_base_array_concat(t68, t69, t70, (char)97, t63, t64, (char)97, t66, t71, (char)101);
    t73 = ((STD_STANDARD) + 384);
    t76 = (t0 + 2808U);
    t77 = *((char **)t76);
    t78 = *((int *)t77);
    t76 = xsi_int_to_mem(t78);
    t79 = xsi_string_variable_get_image(t75, t73, t76);
    t82 = ((STD_STANDARD) + 1008);
    t80 = xsi_base_array_concat(t80, t81, t82, (char)97, t68, t69, (char)97, t79, t75, (char)101);
    t83 = (t0 + 8003);
    t87 = ((STD_STANDARD) + 1008);
    t89 = (t88 + 0U);
    t90 = (t89 + 0U);
    *((int *)t90) = 1;
    t90 = (t89 + 4U);
    *((int *)t90) = 5;
    t90 = (t89 + 8U);
    *((int *)t90) = 1;
    t91 = (5 - 1);
    t26 = (t91 * 1);
    t26 = (t26 + 1);
    t90 = (t89 + 12U);
    *((unsigned int *)t90) = t26;
    t85 = xsi_base_array_concat(t85, t86, t87, (char)97, t80, t81, (char)97, t83, t88, (char)101);
    t90 = ((STD_STANDARD) + 384);
    t93 = (t0 + 2928U);
    t94 = *((char **)t93);
    t95 = *((int *)t94);
    t93 = xsi_int_to_mem(t95);
    t96 = xsi_string_variable_get_image(t92, t90, t93);
    t99 = ((STD_STANDARD) + 1008);
    t97 = xsi_base_array_concat(t97, t98, t99, (char)97, t85, t86, (char)97, t96, t92, (char)101);
    t100 = (t7 + 12U);
    t26 = *((unsigned int *)t100);
    t26 = (t26 * 1U);
    t101 = (6U + t26);
    t102 = (t101 + 9U);
    t103 = (t42 + 12U);
    t104 = *((unsigned int *)t103);
    t105 = (t102 + t104);
    t106 = (t105 + 5U);
    t107 = (t58 + 12U);
    t108 = *((unsigned int *)t107);
    t109 = (t106 + t108);
    t110 = (t109 + 15U);
    t111 = (t75 + 12U);
    t112 = *((unsigned int *)t111);
    t113 = (t110 + t112);
    t114 = (t113 + 5U);
    t115 = (t92 + 12U);
    t116 = *((unsigned int *)t115);
    t117 = (t114 + t116);
    xsi_report(t97, t117, (unsigned char)2);
    goto LAB19;

}

static void work_a_2265086398_3553469787_p_1(char *t0)
{
    char t15[16];
    char t19[16];
    char t21[16];
    char *t1;
    char *t2;
    char *t3;
    char *t4;
    char *t5;
    char *t6;
    unsigned char t7;
    int t8;
    int t9;
    int t10;
    unsigned char t11;
    int t12;
    unsigned char t13;
    char *t14;
    unsigned int t16;
    char *t17;
    char *t18;
    char *t20;
    char *t22;
    char *t23;
    unsigned int t24;

LAB0:    t1 = (t0 + 4280U);
    t2 = *((char **)t1);
    if (t2 == 0)
        goto LAB2;

LAB3:    goto *t2;

LAB2:    xsi_set_current_line(88, ng0);
    t2 = (t0 + 4744);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)3;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(88, ng0);
    t2 = (t0 + 4808);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)2;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(88, ng0);
    t2 = (t0 + 4872);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)2;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(89, ng0);
    t2 = (t0 + 4088);
    work_a_2265086398_3553469787_sub_2033424711_826851393(t0, t2);
    xsi_set_current_line(90, ng0);
    t2 = (t0 + 4088);
    work_a_2265086398_3553469787_sub_2033424711_826851393(t0, t2);
    xsi_set_current_line(91, ng0);
    t2 = (t0 + 1992U);
    t3 = *((char **)t2);
    t2 = (t0 + 7852U);
    t8 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t2);
    t9 = xsi_vhdl_pow(2, 16);
    t10 = (t9 - 1);
    t11 = (t8 != t10);
    if (t11 == 1)
        goto LAB7;

LAB8:    t4 = (t0 + 2152U);
    t5 = *((char **)t4);
    t4 = (t0 + 7868U);
    t12 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t5, t4);
    t13 = (t12 != 0);
    t7 = t13;

LAB9:    if (t7 != 0)
        goto LAB4;

LAB6:
LAB5:    xsi_set_current_line(96, ng0);
    t2 = (t0 + 4744);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)2;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(98, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8063);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 12;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (12 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 1000, 5, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(99, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8075);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 15;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (15 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 2000, 9, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(100, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8090);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 11;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (11 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 500, 12, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(101, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8101);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 19;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (19 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 500, 3, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(102, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8120);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 16;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (16 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 100, 7, (unsigned char)2, (unsigned char)2, t3, t15);
    xsi_set_current_line(103, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8136);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 11;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (11 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 65000, 2, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(104, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8147);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 13;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (13 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 400, 1, (unsigned char)3, (unsigned char)3, t3, t15);
    xsi_set_current_line(105, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8160);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 11;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (11 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 300, 40, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(106, ng0);
    t2 = (t0 + 4088);
    t3 = (t0 + 8171);
    t5 = (t15 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 1;
    t6 = (t5 + 4U);
    *((int *)t6) = 12;
    t6 = (t5 + 8U);
    *((int *)t6) = 1;
    t8 = (12 - 1);
    t16 = (t8 * 1);
    t16 = (t16 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t16;
    work_a_2265086398_3553469787_sub_2860728892_826851393(t0, t2, 700, 20, (unsigned char)3, (unsigned char)2, t3, t15);
    xsi_set_current_line(108, ng0);
    t2 = (t0 + 3048U);
    t3 = *((char **)t2);
    t8 = *((int *)t3);
    t7 = (t8 == 0);
    if (t7 == 0)
        goto LAB10;

LAB11:    xsi_set_current_line(111, ng0);
    t2 = (t0 + 8214);
    xsi_report(t2, 54U, (unsigned char)0);
    xsi_set_current_line(113, ng0);
    if ((unsigned char)0 == 0)
        goto LAB12;

LAB13:    xsi_set_current_line(114, ng0);

LAB16:    *((char **)t1) = &&LAB17;

LAB1:    return;
LAB4:    xsi_set_current_line(93, ng0);
    t6 = (t0 + 8008);
    xsi_report(t6, 55U, (unsigned char)2);
    xsi_set_current_line(94, ng0);
    t2 = (t0 + 3048U);
    t3 = *((char **)t2);
    t8 = *((int *)t3);
    t9 = (t8 + 1);
    t2 = (t0 + 3048U);
    t4 = *((char **)t2);
    t2 = (t4 + 0);
    *((int *)t2) = t9;
    goto LAB5;

LAB7:    t7 = (unsigned char)1;
    goto LAB9;

LAB10:    t2 = (t0 + 8183);
    t5 = ((STD_STANDARD) + 384);
    t6 = (t0 + 3048U);
    t14 = *((char **)t6);
    t9 = *((int *)t14);
    t6 = xsi_int_to_mem(t9);
    t17 = xsi_string_variable_get_image(t15, t5, t6);
    t20 = ((STD_STANDARD) + 1008);
    t22 = (t21 + 0U);
    t23 = (t22 + 0U);
    *((int *)t23) = 1;
    t23 = (t22 + 4U);
    *((int *)t23) = 31;
    t23 = (t22 + 8U);
    *((int *)t23) = 1;
    t10 = (31 - 1);
    t16 = (t10 * 1);
    t16 = (t16 + 1);
    t23 = (t22 + 12U);
    *((unsigned int *)t23) = t16;
    t18 = xsi_base_array_concat(t18, t19, t20, (char)97, t2, t21, (char)97, t17, t15, (char)101);
    t23 = (t15 + 12U);
    t16 = *((unsigned int *)t23);
    t24 = (31U + t16);
    xsi_report(t18, t24, (unsigned char)3);
    goto LAB11;

LAB12:    t2 = (t0 + 8268);
    xsi_report(t2, 6U, (unsigned char)3);
    goto LAB13;

LAB14:    goto LAB2;

LAB15:    goto LAB14;

LAB17:    goto LAB15;

}


extern void work_a_2265086398_3553469787_init()
{
	static char *pe[] = {(void *)work_a_2265086398_3553469787_p_0,(void *)work_a_2265086398_3553469787_p_1};
	static char *se[] = {(void *)work_a_2265086398_3553469787_sub_2033424711_826851393,(void *)work_a_2265086398_3553469787_sub_2860728892_826851393};
	xsi_register_didat("work_a_2265086398_3553469787", "isim/tb_min_tracker_isim_beh.exe.sim/work/a_2265086398_3553469787.didat");
	xsi_register_executes(pe);
	xsi_register_subprogram_executes(se);
}
