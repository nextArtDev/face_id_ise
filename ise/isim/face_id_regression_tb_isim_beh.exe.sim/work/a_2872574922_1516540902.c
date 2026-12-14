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
static const char *ng0 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/rtl/sad_accumulator.vhd";
extern char *IEEE_P_2592010699;
extern char *IEEE_P_1242562249;

char *ieee_p_1242562249_sub_1547198987_1035706684(char *, char *, char *, char *, char *, char *);
char *ieee_p_1242562249_sub_2045698577_1035706684(char *, char *, char *, char *, int );
unsigned char ieee_p_2592010699_sub_1744673427_503743352(char *, char *, unsigned int , unsigned int );


static void work_a_2872574922_1516540902_p_0(char *t0)
{
    unsigned char t1;
    char *t2;

LAB0:    xsi_set_current_line(52, ng0);
    t1 = (16 >= 8);
    if (t1 == 0)
        goto LAB2;

LAB3:
LAB1:    return;
LAB2:    t2 = (t0 + 7292);
    xsi_report(t2, 46U, (unsigned char)3);
    goto LAB3;

}

static void work_a_2872574922_1516540902_p_1(char *t0)
{
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    unsigned char t6;
    char *t7;

LAB0:    xsi_set_current_line(55, ng0);
    t1 = xsi_vhdl_pow(2, 16);
    t2 = (t1 - 1);
    t3 = xsi_vhdl_pow(2, 8);
    t4 = (t3 - 1);
    t5 = (256 * t4);
    t6 = (t2 >= t5);
    if (t6 == 0)
        goto LAB2;

LAB3:
LAB1:    return;
LAB2:    t7 = (t0 + 7338);
    xsi_report(t7, 62U, (unsigned char)3);
    goto LAB3;

}

static void work_a_2872574922_1516540902_p_2(char *t0)
{
    char *t1;
    char *t2;
    char *t3;
    char *t4;
    char *t5;
    char *t6;
    char *t7;

LAB0:    xsi_set_current_line(59, ng0);

LAB3:    t1 = (t0 + 1992U);
    t2 = *((char **)t1);
    t1 = (t0 + 4672);
    t3 = (t1 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    memcpy(t6, t2, 16U);
    xsi_driver_first_trans_fast_port(t1);

LAB2:    t7 = (t0 + 4576);
    *((int *)t7) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

static void work_a_2872574922_1516540902_p_3(char *t0)
{
    char t13[16];
    char t14[16];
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
    unsigned int t15;
    unsigned int t16;
    char *t17;
    char *t18;
    char *t19;
    char *t20;

LAB0:    xsi_set_current_line(63, ng0);
    t1 = (t0 + 992U);
    t2 = ieee_p_2592010699_sub_1744673427_503743352(IEEE_P_2592010699, t1, 0U, 0U);
    if (t2 != 0)
        goto LAB2;

LAB4:
LAB3:    t1 = (t0 + 4592);
    *((int *)t1) = 1;

LAB1:    return;
LAB2:    xsi_set_current_line(64, ng0);
    t3 = (t0 + 1192U);
    t4 = *((char **)t3);
    t5 = *((unsigned char *)t4);
    t6 = (t5 == (unsigned char)3);
    if (t6 != 0)
        goto LAB5;

LAB7:    t1 = (t0 + 1352U);
    t3 = *((char **)t1);
    t2 = *((unsigned char *)t3);
    t5 = (t2 == (unsigned char)3);
    if (t5 != 0)
        goto LAB8;

LAB9:    t1 = (t0 + 1512U);
    t3 = *((char **)t1);
    t2 = *((unsigned char *)t3);
    t5 = (t2 == (unsigned char)3);
    if (t5 != 0)
        goto LAB10;

LAB11:
LAB6:    goto LAB3;

LAB5:    xsi_set_current_line(65, ng0);
    t3 = xsi_get_transient_memory(16U);
    memset(t3, 0, 16U);
    t7 = t3;
    memset(t7, (unsigned char)2, 16U);
    t8 = (t0 + 4736);
    t9 = (t8 + 56U);
    t10 = *((char **)t9);
    t11 = (t10 + 56U);
    t12 = *((char **)t11);
    memcpy(t12, t3, 16U);
    xsi_driver_first_trans_fast(t8);
    goto LAB6;

LAB8:    xsi_set_current_line(67, ng0);
    t1 = xsi_get_transient_memory(16U);
    memset(t1, 0, 16U);
    t4 = t1;
    memset(t4, (unsigned char)2, 16U);
    t7 = (t0 + 4736);
    t8 = (t7 + 56U);
    t9 = *((char **)t8);
    t10 = (t9 + 56U);
    t11 = *((char **)t10);
    memcpy(t11, t1, 16U);
    xsi_driver_first_trans_fast(t7);
    goto LAB6;

LAB10:    xsi_set_current_line(69, ng0);
    t1 = (t0 + 1992U);
    t4 = *((char **)t1);
    t1 = (t0 + 7228U);
    t7 = (t0 + 1672U);
    t8 = *((char **)t7);
    t7 = (t0 + 7196U);
    t9 = ieee_p_1242562249_sub_2045698577_1035706684(IEEE_P_1242562249, t14, t8, t7, 16);
    t10 = ieee_p_1242562249_sub_1547198987_1035706684(IEEE_P_1242562249, t13, t4, t1, t9, t14);
    t11 = (t13 + 12U);
    t15 = *((unsigned int *)t11);
    t16 = (1U * t15);
    t6 = (16U != t16);
    if (t6 == 1)
        goto LAB12;

LAB13:    t12 = (t0 + 4736);
    t17 = (t12 + 56U);
    t18 = *((char **)t17);
    t19 = (t18 + 56U);
    t20 = *((char **)t19);
    memcpy(t20, t10, 16U);
    xsi_driver_first_trans_fast(t12);
    goto LAB6;

LAB12:    xsi_size_not_matching(16U, t16, 0);
    goto LAB13;

}


extern void work_a_2872574922_1516540902_init()
{
	static char *pe[] = {(void *)work_a_2872574922_1516540902_p_0,(void *)work_a_2872574922_1516540902_p_1,(void *)work_a_2872574922_1516540902_p_2,(void *)work_a_2872574922_1516540902_p_3};
	xsi_register_didat("work_a_2872574922_1516540902", "isim/face_id_regression_tb_isim_beh.exe.sim/work/a_2872574922_1516540902.didat");
	xsi_register_executes(pe);
}
