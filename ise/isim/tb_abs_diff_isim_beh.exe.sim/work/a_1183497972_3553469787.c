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
static const char *ng0 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/tb/tb_abs_diff.vhd";
extern char *IEEE_P_1242562249;
extern char *STD_STANDARD;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
char *ieee_p_1242562249_sub_180853171_1035706684(char *, char *, int , int );


static void work_a_1183497972_3553469787_p_0(char *t0)
{
    char t14[16];
    char t27[16];
    char t28[16];
    char t30[16];
    char t32[16];
    char t35[16];
    char t40[16];
    char t45[16];
    char t47[16];
    char t50[16];
    char t55[16];
    char t60[16];
    char t62[16];
    char t66[16];
    char t72[16];
    char *t1;
    char *t2;
    char *t3;
    int t4;
    char *t5;
    int t6;
    int t7;
    char *t8;
    char *t9;
    int t10;
    char *t11;
    int t12;
    int t13;
    char *t15;
    char *t16;
    char *t17;
    char *t18;
    char *t19;
    char *t20;
    char *t21;
    int64 t22;
    unsigned char t23;
    int t24;
    int t25;
    int t26;
    unsigned int t29;
    char *t31;
    char *t33;
    char *t34;
    char *t36;
    char *t37;
    char *t38;
    char *t39;
    char *t41;
    char *t42;
    char *t44;
    char *t46;
    char *t48;
    char *t49;
    char *t51;
    char *t52;
    char *t53;
    char *t54;
    char *t56;
    char *t57;
    char *t59;
    char *t61;
    char *t63;
    char *t64;
    int t65;
    char *t67;
    char *t68;
    int t69;
    char *t70;
    char *t71;
    char *t73;
    char *t74;
    unsigned int t75;
    unsigned int t76;
    char *t77;
    unsigned int t78;
    unsigned int t79;
    unsigned int t80;
    char *t81;
    unsigned int t82;
    unsigned int t83;
    unsigned int t84;
    char *t85;
    unsigned int t86;
    unsigned int t87;

LAB0:    t1 = (t0 + 3112U);
    t2 = *((char **)t1);
    if (t2 == 0)
        goto LAB2;

LAB3:    goto *t2;

LAB2:    xsi_set_current_line(40, ng0);
    t2 = (t0 + 2128U);
    t3 = *((char **)t2);
    t2 = (t3 + 0);
    *((int *)t2) = 0;
    xsi_set_current_line(41, ng0);
    t2 = (t0 + 1768U);
    t3 = *((char **)t2);
    t4 = *((int *)t3);
    t2 = (t0 + 5856);
    *((int *)t2) = 0;
    t5 = (t0 + 5860);
    *((int *)t5) = t4;
    t6 = 0;
    t7 = t4;

LAB4:    if (t6 <= t7)
        goto LAB5;

LAB7:    xsi_set_current_line(64, ng0);
    t2 = (t0 + 2128U);
    t3 = *((char **)t2);
    t4 = *((int *)t3);
    t23 = (t4 == 0);
    if (t23 == 0)
        goto LAB27;

LAB28:    xsi_set_current_line(67, ng0);
    t2 = (t0 + 5949);
    t5 = ((STD_STANDARD) + 384);
    t4 = xsi_vhdl_pow(2, 8);
    t6 = xsi_vhdl_pow(2, 8);
    t7 = (t4 * t6);
    t8 = xsi_int_to_mem(t7);
    t9 = xsi_string_variable_get_image(t14, t5, t8);
    t15 = ((STD_STANDARD) + 1008);
    t16 = (t28 + 0U);
    t17 = (t16 + 0U);
    *((int *)t17) = 1;
    t17 = (t16 + 4U);
    *((int *)t17) = 26;
    t17 = (t16 + 8U);
    *((int *)t17) = 1;
    t10 = (26 - 1);
    t29 = (t10 * 1);
    t29 = (t29 + 1);
    t17 = (t16 + 12U);
    *((unsigned int *)t17) = t29;
    t11 = xsi_base_array_concat(t11, t27, t15, (char)97, t2, t28, (char)97, t9, t14, (char)101);
    t17 = (t0 + 5975);
    t20 = ((STD_STANDARD) + 1008);
    t21 = (t32 + 0U);
    t31 = (t21 + 0U);
    *((int *)t31) = 1;
    t31 = (t21 + 4U);
    *((int *)t31) = 26;
    t31 = (t21 + 8U);
    *((int *)t31) = 1;
    t12 = (26 - 1);
    t29 = (t12 * 1);
    t29 = (t29 + 1);
    t31 = (t21 + 12U);
    *((unsigned int *)t31) = t29;
    t19 = xsi_base_array_concat(t19, t30, t20, (char)97, t11, t27, (char)97, t17, t32, (char)101);
    t29 = (26U + 5U);
    t75 = (t29 + 26U);
    xsi_report(t19, t75, (unsigned char)0);
    xsi_set_current_line(70, ng0);
    if ((unsigned char)0 == 0)
        goto LAB29;

LAB30:    xsi_set_current_line(71, ng0);

LAB33:    *((char **)t1) = &&LAB34;

LAB1:    return;
LAB5:    xsi_set_current_line(42, ng0);
    t8 = (t0 + 1768U);
    t9 = *((char **)t8);
    t10 = *((int *)t9);
    t8 = (t0 + 5864);
    *((int *)t8) = 0;
    t11 = (t0 + 5868);
    *((int *)t11) = t10;
    t12 = 0;
    t13 = t10;

LAB8:    if (t12 <= t13)
        goto LAB9;

LAB11:
LAB6:    t2 = (t0 + 5856);
    t6 = *((int *)t2);
    t3 = (t0 + 5860);
    t7 = *((int *)t3);
    if (t6 == t7)
        goto LAB7;

LAB26:    t4 = (t6 + 1);
    t6 = t4;
    t5 = (t0 + 5856);
    *((int *)t5) = t6;
    goto LAB4;

LAB9:    xsi_set_current_line(43, ng0);
    t15 = (t0 + 5856);
    t16 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t14, *((int *)t15), 8);
    t17 = (t0 + 3496);
    t18 = (t17 + 56U);
    t19 = *((char **)t18);
    t20 = (t19 + 56U);
    t21 = *((char **)t20);
    memcpy(t21, t16, 8U);
    xsi_driver_first_trans_fast(t17);
    xsi_set_current_line(44, ng0);
    t2 = (t0 + 5864);
    t3 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t14, *((int *)t2), 8);
    t5 = (t0 + 3560);
    t8 = (t5 + 56U);
    t9 = *((char **)t8);
    t11 = (t9 + 56U);
    t15 = *((char **)t11);
    memcpy(t15, t3, 8U);
    xsi_driver_first_trans_fast(t5);
    xsi_set_current_line(45, ng0);
    t22 = (1 * 1000LL);
    t2 = (t0 + 2920);
    xsi_process_wait(t2, t22);

LAB14:    *((char **)t1) = &&LAB15;
    goto LAB1;

LAB10:    t2 = (t0 + 5864);
    t12 = *((int *)t2);
    t3 = (t0 + 5868);
    t13 = *((int *)t3);
    if (t12 == t13)
        goto LAB11;

LAB25:    t4 = (t12 + 1);
    t12 = t4;
    t5 = (t0 + 5864);
    *((int *)t5) = t12;
    goto LAB8;

LAB12:    xsi_set_current_line(46, ng0);
    t2 = (t0 + 1352U);
    t3 = *((char **)t2);
    t2 = (t0 + 5788U);
    t4 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t2);
    t5 = (t0 + 2008U);
    t8 = *((char **)t5);
    t5 = (t8 + 0);
    *((int *)t5) = t4;
    xsi_set_current_line(47, ng0);
    t2 = (t0 + 5856);
    t3 = (t0 + 5864);
    t4 = *((int *)t2);
    t10 = *((int *)t3);
    t23 = (t4 >= t10);
    if (t23 != 0)
        goto LAB16;

LAB18:    xsi_set_current_line(50, ng0);
    t2 = (t0 + 5864);
    t3 = (t0 + 5856);
    t4 = *((int *)t2);
    t10 = *((int *)t3);
    t24 = (t4 - t10);
    t5 = (t0 + 1888U);
    t8 = *((char **)t5);
    t5 = (t8 + 0);
    *((int *)t5) = t24;

LAB17:    xsi_set_current_line(52, ng0);
    t2 = (t0 + 2008U);
    t3 = *((char **)t2);
    t4 = *((int *)t3);
    t2 = (t0 + 1888U);
    t5 = *((char **)t2);
    t10 = *((int *)t5);
    t23 = (t4 != t10);
    if (t23 != 0)
        goto LAB19;

LAB21:
LAB20:    goto LAB10;

LAB13:    goto LAB12;

LAB15:    goto LAB13;

LAB16:    xsi_set_current_line(48, ng0);
    t5 = (t0 + 5856);
    t8 = (t0 + 5864);
    t24 = *((int *)t5);
    t25 = *((int *)t8);
    t26 = (t24 - t25);
    t9 = (t0 + 1888U);
    t11 = *((char **)t9);
    t9 = (t11 + 0);
    *((int *)t9) = t26;
    goto LAB17;

LAB19:    xsi_set_current_line(53, ng0);
    t2 = (t0 + 2128U);
    t8 = *((char **)t2);
    t24 = *((int *)t8);
    t25 = (t24 + 1);
    t2 = (t0 + 2128U);
    t9 = *((char **)t2);
    t2 = (t9 + 0);
    *((int *)t2) = t25;
    xsi_set_current_line(54, ng0);
    t2 = (t0 + 2128U);
    t3 = *((char **)t2);
    t4 = *((int *)t3);
    t23 = (t4 <= 5);
    if (t23 != 0)
        goto LAB22;

LAB24:
LAB23:    goto LAB20;

LAB22:    xsi_set_current_line(55, ng0);
    t2 = (t0 + 5872);
    t8 = ((STD_STANDARD) + 384);
    t9 = (t0 + 5856);
    t11 = xsi_int_to_mem(*((int *)t9));
    t15 = xsi_string_variable_get_image(t14, t8, t11);
    t17 = ((STD_STANDARD) + 1008);
    t18 = (t28 + 0U);
    t19 = (t18 + 0U);
    *((int *)t19) = 1;
    t19 = (t18 + 4U);
    *((int *)t19) = 15;
    t19 = (t18 + 8U);
    *((int *)t19) = 1;
    t10 = (15 - 1);
    t29 = (t10 * 1);
    t29 = (t29 + 1);
    t19 = (t18 + 12U);
    *((unsigned int *)t19) = t29;
    t16 = xsi_base_array_concat(t16, t27, t17, (char)97, t2, t28, (char)97, t15, t14, (char)101);
    t19 = (t0 + 5887);
    t31 = ((STD_STANDARD) + 1008);
    t33 = (t32 + 0U);
    t34 = (t33 + 0U);
    *((int *)t34) = 1;
    t34 = (t33 + 4U);
    *((int *)t34) = 1;
    t34 = (t33 + 8U);
    *((int *)t34) = 1;
    t24 = (1 - 1);
    t29 = (t24 * 1);
    t29 = (t29 + 1);
    t34 = (t33 + 12U);
    *((unsigned int *)t34) = t29;
    t21 = xsi_base_array_concat(t21, t30, t31, (char)97, t16, t27, (char)97, t19, t32, (char)101);
    t34 = ((STD_STANDARD) + 384);
    t36 = (t0 + 5864);
    t37 = xsi_int_to_mem(*((int *)t36));
    t38 = xsi_string_variable_get_image(t35, t34, t37);
    t41 = ((STD_STANDARD) + 1008);
    t39 = xsi_base_array_concat(t39, t40, t41, (char)97, t21, t30, (char)97, t38, t35, (char)101);
    t42 = (t0 + 5888);
    t46 = ((STD_STANDARD) + 1008);
    t48 = (t47 + 0U);
    t49 = (t48 + 0U);
    *((int *)t49) = 1;
    t49 = (t48 + 4U);
    *((int *)t49) = 4;
    t49 = (t48 + 8U);
    *((int *)t49) = 1;
    t25 = (4 - 1);
    t29 = (t25 * 1);
    t29 = (t29 + 1);
    t49 = (t48 + 12U);
    *((unsigned int *)t49) = t29;
    t44 = xsi_base_array_concat(t44, t45, t46, (char)97, t39, t40, (char)97, t42, t47, (char)101);
    t49 = ((STD_STANDARD) + 384);
    t51 = (t0 + 2008U);
    t52 = *((char **)t51);
    t26 = *((int *)t52);
    t51 = xsi_int_to_mem(t26);
    t53 = xsi_string_variable_get_image(t50, t49, t51);
    t56 = ((STD_STANDARD) + 1008);
    t54 = xsi_base_array_concat(t54, t55, t56, (char)97, t44, t45, (char)97, t53, t50, (char)101);
    t57 = (t0 + 5892);
    t61 = ((STD_STANDARD) + 1008);
    t63 = (t62 + 0U);
    t64 = (t63 + 0U);
    *((int *)t64) = 1;
    t64 = (t63 + 4U);
    *((int *)t64) = 11;
    t64 = (t63 + 8U);
    *((int *)t64) = 1;
    t65 = (11 - 1);
    t29 = (t65 * 1);
    t29 = (t29 + 1);
    t64 = (t63 + 12U);
    *((unsigned int *)t64) = t29;
    t59 = xsi_base_array_concat(t59, t60, t61, (char)97, t54, t55, (char)97, t57, t62, (char)101);
    t64 = ((STD_STANDARD) + 384);
    t67 = (t0 + 1888U);
    t68 = *((char **)t67);
    t69 = *((int *)t68);
    t67 = xsi_int_to_mem(t69);
    t70 = xsi_string_variable_get_image(t66, t64, t67);
    t73 = ((STD_STANDARD) + 1008);
    t71 = xsi_base_array_concat(t71, t72, t73, (char)97, t59, t60, (char)97, t70, t66, (char)101);
    t74 = (t14 + 12U);
    t29 = *((unsigned int *)t74);
    t75 = (15U + t29);
    t76 = (t75 + 1U);
    t77 = (t35 + 12U);
    t78 = *((unsigned int *)t77);
    t79 = (t76 + t78);
    t80 = (t79 + 4U);
    t81 = (t50 + 12U);
    t82 = *((unsigned int *)t81);
    t83 = (t80 + t82);
    t84 = (t83 + 11U);
    t85 = (t66 + 12U);
    t86 = *((unsigned int *)t85);
    t87 = (t84 + t86);
    xsi_report(t71, t87, (unsigned char)2);
    goto LAB23;

LAB27:    t2 = (t0 + 5903);
    t8 = ((STD_STANDARD) + 384);
    t9 = (t0 + 2128U);
    t11 = *((char **)t9);
    t6 = *((int *)t11);
    t9 = xsi_int_to_mem(t6);
    t15 = xsi_string_variable_get_image(t14, t8, t9);
    t17 = ((STD_STANDARD) + 1008);
    t18 = (t28 + 0U);
    t19 = (t18 + 0U);
    *((int *)t19) = 1;
    t19 = (t18 + 4U);
    *((int *)t19) = 46;
    t19 = (t18 + 8U);
    *((int *)t19) = 1;
    t7 = (46 - 1);
    t29 = (t7 * 1);
    t29 = (t29 + 1);
    t19 = (t18 + 12U);
    *((unsigned int *)t19) = t29;
    t16 = xsi_base_array_concat(t16, t27, t17, (char)97, t2, t28, (char)97, t15, t14, (char)101);
    t19 = (t14 + 12U);
    t29 = *((unsigned int *)t19);
    t75 = (46U + t29);
    xsi_report(t16, t75, (unsigned char)3);
    goto LAB28;

LAB29:    t2 = (t0 + 6001);
    xsi_report(t2, 6U, (unsigned char)3);
    goto LAB30;

LAB31:    goto LAB2;

LAB32:    goto LAB31;

LAB34:    goto LAB32;

}


extern void work_a_1183497972_3553469787_init()
{
	static char *pe[] = {(void *)work_a_1183497972_3553469787_p_0};
	xsi_register_didat("work_a_1183497972_3553469787", "isim/tb_abs_diff_isim_beh.exe.sim/work/a_1183497972_3553469787.didat");
	xsi_register_executes(pe);
}
