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
static const char *ng1 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/rtl/face_id_top.vhd";
extern char *WORK_P_0715333819;
extern char *IEEE_P_1242562249;
extern char *IEEE_P_2592010699;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
unsigned char ieee_p_2592010699_sub_1744673427_503743352(char *, char *, unsigned int , unsigned int );


int work_a_0956673991_1516540902_sub_2508505263_2134189630(char *t1, int t2)
{
    char t3[248];
    char t4[8];
    char t8[8];
    char t14[8];
    int t0;
    char *t5;
    char *t6;
    char *t7;
    char *t9;
    char *t10;
    char *t11;
    char *t12;
    char *t13;
    char *t15;
    char *t16;
    char *t17;
    unsigned char t18;
    int t19;
    int t20;
    int t21;

LAB0:    t5 = (t3 + 4U);
    t6 = ((STD_STANDARD) + 832);
    t7 = (t5 + 88U);
    *((char **)t7) = t6;
    t9 = (t5 + 56U);
    *((char **)t9) = t8;
    *((int *)t8) = t2;
    t10 = (t5 + 80U);
    *((unsigned int *)t10) = 4U;
    t11 = (t3 + 124U);
    t12 = ((STD_STANDARD) + 832);
    t13 = (t11 + 88U);
    *((char **)t13) = t12;
    t15 = (t11 + 56U);
    *((char **)t15) = t14;
    *((int *)t14) = 0;
    t16 = (t11 + 80U);
    *((unsigned int *)t16) = 4U;
    t17 = (t4 + 4U);
    *((int *)t17) = t2;
    t18 = (t2 <= 1);
    if (t18 != 0)
        goto LAB2;

LAB4:
LAB3:
LAB6:    t6 = (t5 + 56U);
    t7 = *((char **)t6);
    t19 = *((int *)t7);
    t18 = (t19 > 0);
    if (t18 != 0)
        goto LAB7;

LAB9:    t6 = (t11 + 56U);
    t7 = *((char **)t6);
    t19 = *((int *)t7);
    t0 = t19;

LAB1:    return t0;
LAB2:    t0 = 1;
    goto LAB1;

LAB5:    goto LAB3;

LAB7:    t6 = (t11 + 56U);
    t9 = *((char **)t6);
    t20 = *((int *)t9);
    t21 = (t20 + 1);
    t6 = (t11 + 56U);
    t10 = *((char **)t6);
    t6 = (t10 + 0);
    *((int *)t6) = t21;
    t6 = (t5 + 56U);
    t7 = *((char **)t6);
    t19 = *((int *)t7);
    t20 = (t19 / 2);
    t6 = (t5 + 56U);
    t9 = *((char **)t6);
    t6 = (t9 + 0);
    *((int *)t6) = t20;
    goto LAB6;

LAB8:;
LAB10:;
}

static void work_a_0956673991_1516540902_p_0(char *t0)
{
    unsigned char t1;
    char *t2;

LAB0:    xsi_set_current_line(90, ng1);
    t1 = (1 == 1);
    if (t1 == 0)
        goto LAB2;

LAB3:
LAB1:    return;
LAB2:    t2 = (t0 + 14739);
    xsi_report(t2, 75U, (unsigned char)3);
    goto LAB3;

}

static void work_a_0956673991_1516540902_p_1(char *t0)
{
    char *t1;
    char *t2;
    char *t3;
    char *t4;
    char *t5;
    char *t6;
    char *t7;

LAB0:    xsi_set_current_line(94, ng1);

LAB3:    t1 = (t0 + 3112U);
    t2 = *((char **)t1);
    t1 = (t0 + 7528);
    t3 = (t1 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    memcpy(t6, t2, 16U);
    xsi_driver_first_trans_fast_port(t1);

LAB2:    t7 = (t0 + 7416);
    *((int *)t7) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

static void work_a_0956673991_1516540902_p_2(char *t0)
{
    char *t1;
    char *t2;
    char *t3;
    int t4;
    int t5;
    unsigned int t6;
    unsigned int t7;
    unsigned int t8;
    char *t9;
    char *t10;
    char *t11;
    char *t12;
    char *t13;
    char *t14;
    char *t15;

LAB0:    xsi_set_current_line(96, ng1);

LAB3:    t1 = ((WORK_P_0715333819) + 2128U);
    t2 = *((char **)t1);
    t1 = (t0 + 4392U);
    t3 = *((char **)t1);
    t1 = (t0 + 12500U);
    t4 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t1);
    t5 = (t4 - 0);
    t6 = (t5 * 1);
    xsi_vhdl_check_range_of_index(0, 199, 1, t4);
    t7 = (6U * t6);
    t8 = (0 + t7);
    t9 = (t2 + t8);
    t10 = (t0 + 7592);
    t11 = (t10 + 56U);
    t12 = *((char **)t11);
    t13 = (t12 + 56U);
    t14 = *((char **)t13);
    memcpy(t14, t9, 6U);
    xsi_driver_first_trans_fast(t10);

LAB2:    t15 = (t0 + 7432);
    *((int *)t15) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

static void work_a_0956673991_1516540902_p_3(char *t0)
{
    char *t1;
    unsigned char t2;
    char *t3;
    char *t4;
    unsigned char t5;
    unsigned char t6;
    char *t7;
    char *t8;
    int t9;
    int t10;
    unsigned int t11;
    unsigned int t12;
    unsigned int t13;
    char *t14;
    char *t15;
    char *t16;
    char *t17;
    char *t18;

LAB0:    xsi_set_current_line(127, ng1);
    t1 = (t0 + 992U);
    t2 = ieee_p_2592010699_sub_1744673427_503743352(IEEE_P_2592010699, t1, 0U, 0U);
    if (t2 != 0)
        goto LAB2;

LAB4:
LAB3:    t1 = (t0 + 7448);
    *((int *)t1) = 1;

LAB1:    return;
LAB2:    xsi_set_current_line(128, ng1);
    t3 = (t0 + 3272U);
    t4 = *((char **)t3);
    t5 = *((unsigned char *)t4);
    t6 = (t5 == (unsigned char)3);
    if (t6 != 0)
        goto LAB5;

LAB7:
LAB6:    xsi_set_current_line(131, ng1);
    t1 = (t0 + 2312U);
    t3 = *((char **)t1);
    t1 = (t0 + 4232U);
    t4 = *((char **)t1);
    t1 = (t0 + 12484U);
    t9 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t4, t1);
    t10 = (t9 - 0);
    t11 = (t10 * 1);
    xsi_vhdl_check_range_of_index(0, 255, 1, t9);
    t12 = (8U * t11);
    t13 = (0 + t12);
    t7 = (t3 + t13);
    t8 = (t0 + 7720);
    t14 = (t8 + 56U);
    t15 = *((char **)t14);
    t16 = (t15 + 56U);
    t17 = *((char **)t16);
    memcpy(t17, t7, 8U);
    xsi_driver_first_trans_fast(t8);
    goto LAB3;

LAB5:    xsi_set_current_line(129, ng1);
    t3 = (t0 + 1512U);
    t7 = *((char **)t3);
    t3 = (t0 + 4072U);
    t8 = *((char **)t3);
    t3 = (t0 + 12468U);
    t9 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t8, t3);
    t10 = (t9 - 0);
    t11 = (t10 * 1);
    t12 = (8U * t11);
    t13 = (0U + t12);
    t14 = (t0 + 7656);
    t15 = (t14 + 56U);
    t16 = *((char **)t15);
    t17 = (t16 + 56U);
    t18 = *((char **)t17);
    memcpy(t18, t7, 8U);
    xsi_driver_first_trans_delta(t14, t13, 8U, 0LL);
    goto LAB6;

}


extern void work_a_0956673991_1516540902_init()
{
	static char *pe[] = {(void *)work_a_0956673991_1516540902_p_0,(void *)work_a_0956673991_1516540902_p_1,(void *)work_a_0956673991_1516540902_p_2,(void *)work_a_0956673991_1516540902_p_3};
	static char *se[] = {(void *)work_a_0956673991_1516540902_sub_2508505263_2134189630};
	xsi_register_didat("work_a_0956673991_1516540902", "isim/face_id_regression_tb_isim_beh.exe.sim/work/a_0956673991_1516540902.didat");
	xsi_register_executes(pe);
	xsi_register_subprogram_executes(se);
}
