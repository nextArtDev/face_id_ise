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
extern char *STD_STANDARD;
extern char *WORK_P_0715333819;
static const char *ng2 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/rtl/template_rom.vhd";
extern char *IEEE_P_2592010699;
extern char *IEEE_P_1242562249;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
unsigned char ieee_p_2592010699_sub_1744673427_503743352(char *, char *, unsigned int , unsigned int );


char *work_a_3363908156_1516540902_sub_3978655672_2134189630(char *t1, char *t2)
{
    char t3[248];
    char t5[32];
    char t14[409600];
    char t21[8];
    char *t0;
    char *t6;
    char *t7;
    int t8;
    unsigned int t9;
    char *t10;
    int t11;
    char *t12;
    char *t13;
    char *t15;
    char *t16;
    char *t17;
    char *t18;
    char *t19;
    char *t20;
    char *t22;
    char *t23;
    char *t24;
    char *t25;
    int t26;
    int t27;
    int t28;
    int t29;
    char *t30;
    int t31;
    int t32;
    int t33;
    int t34;
    char *t35;
    int t36;
    char *t37;
    int t38;
    int t39;
    unsigned int t40;
    int t41;
    unsigned int t42;
    unsigned int t43;
    unsigned int t44;
    unsigned int t45;
    char *t46;
    char *t47;
    char *t48;
    int t49;
    int t50;
    char *t51;
    int t52;
    int t53;
    unsigned int t54;
    char *t55;
    int t56;
    unsigned int t57;
    unsigned int t58;
    char *t59;

LAB0:    t6 = (t5 + 0U);
    t7 = (t6 + 0U);
    *((int *)t7) = 0;
    t7 = (t6 + 4U);
    *((int *)t7) = 51199;
    t7 = (t6 + 8U);
    *((int *)t7) = 1;
    t8 = (51199 - 0);
    t9 = (t8 * 1);
    t9 = (t9 + 1);
    t7 = (t6 + 12U);
    *((unsigned int *)t7) = t9;
    t7 = (t5 + 16U);
    t10 = (t7 + 0U);
    *((int *)t10) = 7;
    t10 = (t7 + 4U);
    *((int *)t10) = 0;
    t10 = (t7 + 8U);
    *((int *)t10) = -1;
    t11 = (0 - 7);
    t9 = (t11 * -1);
    t9 = (t9 + 1);
    t10 = (t7 + 12U);
    *((unsigned int *)t10) = t9;
    t10 = (t3 + 4U);
    t12 = (t1 + 4424);
    t13 = (t10 + 88U);
    *((char **)t13) = t12;
    t15 = (t10 + 56U);
    *((char **)t15) = t14;
    xsi_type_set_default_value(t12, t14, t5);
    t16 = (t10 + 64U);
    *((char **)t16) = t5;
    t17 = (t10 + 80U);
    *((unsigned int *)t17) = 409600U;
    t18 = (t3 + 124U);
    t19 = ((STD_STANDARD) + 832);
    t20 = (t18 + 88U);
    *((char **)t20) = t19;
    t22 = (t18 + 56U);
    *((char **)t22) = t21;
    *((int *)t21) = 0;
    t23 = (t18 + 80U);
    *((unsigned int *)t23) = 4U;
    t24 = ((WORK_P_0715333819) + 1648U);
    t25 = *((char **)t24);
    t26 = *((int *)t25);
    t27 = (t26 - 1);
    t28 = 0;
    t29 = t27;

LAB2:    if (t28 <= t29)
        goto LAB3;

LAB5:    t6 = (t10 + 56U);
    t7 = *((char **)t6);
    t6 = (t5 + 12U);
    t9 = *((unsigned int *)t6);
    t9 = (t9 * 8U);
    t0 = xsi_get_transient_memory(t9);
    memcpy(t0, t7, t9);
    t12 = (t5 + 0U);
    t8 = *((int *)t12);
    t13 = (t5 + 4U);
    t11 = *((int *)t13);
    t15 = (t5 + 8U);
    t26 = *((int *)t15);
    t16 = (t2 + 0U);
    t17 = (t16 + 0U);
    *((int *)t17) = t8;
    t17 = (t16 + 4U);
    *((int *)t17) = t11;
    t17 = (t16 + 8U);
    *((int *)t17) = t26;
    t27 = (t11 - t8);
    t40 = (t27 * t26);
    t40 = (t40 + 1);
    t17 = (t16 + 12U);
    *((unsigned int *)t17) = t40;

LAB1:    return t0;
LAB3:    t24 = ((WORK_P_0715333819) + 1288U);
    t30 = *((char **)t24);
    t31 = *((int *)t30);
    t32 = (t31 - 1);
    t33 = 0;
    t34 = t32;

LAB6:    if (t33 <= t34)
        goto LAB7;

LAB9:
LAB4:    if (t28 == t29)
        goto LAB5;

LAB11:    t8 = (t28 + 1);
    t28 = t8;
    goto LAB2;

LAB7:    t24 = ((WORK_P_0715333819) + 2008U);
    t35 = *((char **)t24);
    t36 = (t33 - 0);
    t9 = (t36 * 1);
    t24 = ((WORK_P_0715333819) + 1288U);
    t37 = *((char **)t24);
    t38 = *((int *)t37);
    t39 = (t38 - 1);
    xsi_vhdl_check_range_of_index(0, t39, 1, t33);
    t40 = (8U * t9);
    t41 = (t28 - 0);
    t42 = (t41 * 1);
    xsi_vhdl_check_range_of_index(0, 199, 1, t28);
    t43 = (2048U * t42);
    t44 = (0 + t43);
    t45 = (t44 + t40);
    t24 = (t35 + t45);
    t46 = (t10 + 56U);
    t47 = *((char **)t46);
    t46 = (t18 + 56U);
    t48 = *((char **)t46);
    t49 = *((int *)t48);
    t46 = (t5 + 0U);
    t50 = *((int *)t46);
    t51 = (t5 + 8U);
    t52 = *((int *)t51);
    t53 = (t49 - t50);
    t54 = (t53 * t52);
    t55 = (t5 + 4U);
    t56 = *((int *)t55);
    xsi_vhdl_check_range_of_index(t50, t56, t52, t49);
    t57 = (8U * t54);
    t58 = (0 + t57);
    t59 = (t47 + t58);
    memcpy(t59, t24, 8U);
    t6 = (t18 + 56U);
    t7 = *((char **)t6);
    t8 = *((int *)t7);
    t11 = (t8 + 1);
    t6 = (t18 + 56U);
    t12 = *((char **)t6);
    t6 = (t12 + 0);
    *((int *)t6) = t11;

LAB8:    if (t33 == t34)
        goto LAB9;

LAB10:    t8 = (t33 + 1);
    t33 = t8;
    goto LAB6;

LAB12:;
}

static void work_a_3363908156_1516540902_p_0(char *t0)
{
    char *t1;
    char *t2;
    char *t3;
    char *t4;
    char *t5;
    char *t6;
    char *t7;

LAB0:    xsi_set_current_line(85, ng2);

LAB3:    t1 = (t0 + 1672U);
    t2 = *((char **)t1);
    t1 = (t0 + 3976);
    t3 = (t1 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    memcpy(t6, t2, 8U);
    xsi_driver_first_trans_fast_port(t1);

LAB2:    t7 = (t0 + 3880);
    *((int *)t7) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

static void work_a_3363908156_1516540902_p_1(char *t0)
{
    char *t1;
    unsigned char t2;
    char *t3;
    char *t4;
    unsigned char t5;
    unsigned char t6;
    char *t7;
    char *t8;
    char *t9;
    char *t10;
    char *t11;
    char *t12;
    int t13;
    int t14;
    int t15;
    int t16;
    unsigned int t17;
    unsigned int t18;
    unsigned int t19;
    char *t20;

LAB0:    xsi_set_current_line(90, ng2);
    t1 = (t0 + 992U);
    t2 = ieee_p_2592010699_sub_1744673427_503743352(IEEE_P_2592010699, t1, 0U, 0U);
    if (t2 != 0)
        goto LAB2;

LAB4:
LAB3:    t1 = (t0 + 3896);
    *((int *)t1) = 1;

LAB1:    return;
LAB2:    xsi_set_current_line(91, ng2);
    t3 = (t0 + 1192U);
    t4 = *((char **)t3);
    t5 = *((unsigned char *)t4);
    t6 = (t5 == (unsigned char)3);
    if (t6 != 0)
        goto LAB5;

LAB7:    xsi_set_current_line(94, ng2);
    t1 = (t0 + 1352U);
    t3 = *((char **)t1);
    t1 = (t0 + 6504U);
    t13 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t1);
    t4 = (t0 + 2328U);
    t7 = *((char **)t4);
    t4 = (t7 + 0);
    *((int *)t4) = t13;
    xsi_set_current_line(95, ng2);
    t1 = (t0 + 2328U);
    t3 = *((char **)t1);
    t13 = *((int *)t3);
    t1 = (t0 + 2088U);
    t4 = *((char **)t1);
    t14 = *((int *)t4);
    t2 = (t13 < t14);
    if (t2 != 0)
        goto LAB8;

LAB10:    xsi_set_current_line(98, ng2);
    t1 = xsi_get_transient_memory(8U);
    memset(t1, 0, 8U);
    t3 = t1;
    memset(t3, (unsigned char)2, 8U);
    t4 = (t0 + 4040);
    t7 = (t4 + 56U);
    t8 = *((char **)t7);
    t9 = (t8 + 56U);
    t10 = *((char **)t9);
    memcpy(t10, t1, 8U);
    xsi_driver_first_trans_fast(t4);

LAB9:
LAB6:    goto LAB3;

LAB5:    xsi_set_current_line(92, ng2);
    t3 = xsi_get_transient_memory(8U);
    memset(t3, 0, 8U);
    t7 = t3;
    memset(t7, (unsigned char)2, 8U);
    t8 = (t0 + 4040);
    t9 = (t8 + 56U);
    t10 = *((char **)t9);
    t11 = (t10 + 56U);
    t12 = *((char **)t11);
    memcpy(t12, t3, 8U);
    xsi_driver_first_trans_fast(t8);
    goto LAB6;

LAB8:    xsi_set_current_line(96, ng2);
    t1 = (t0 + 2208U);
    t7 = *((char **)t1);
    t1 = (t0 + 2328U);
    t8 = *((char **)t1);
    t15 = *((int *)t8);
    t16 = (t15 - 0);
    t17 = (t16 * 1);
    xsi_vhdl_check_range_of_index(0, 51199, 1, t15);
    t18 = (8U * t17);
    t19 = (0 + t18);
    t1 = (t7 + t19);
    t9 = (t0 + 4040);
    t10 = (t9 + 56U);
    t11 = *((char **)t10);
    t12 = (t11 + 56U);
    t20 = *((char **)t12);
    memcpy(t20, t1, 8U);
    xsi_driver_first_trans_fast(t9);
    goto LAB9;

}


extern void work_a_3363908156_1516540902_init()
{
	static char *pe[] = {(void *)work_a_3363908156_1516540902_p_0,(void *)work_a_3363908156_1516540902_p_1};
	static char *se[] = {(void *)work_a_3363908156_1516540902_sub_3978655672_2134189630};
	xsi_register_didat("work_a_3363908156_1516540902", "isim/face_id_regression_tb_isim_beh.exe.sim/work/a_3363908156_1516540902.didat");
	xsi_register_executes(pe);
	xsi_register_subprogram_executes(se);
}
