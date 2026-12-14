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
static const char *ng0 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/rtl/abs_diff.vhd";
extern char *IEEE_P_1242562249;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
char *ieee_p_1242562249_sub_180853171_1035706684(char *, char *, int , int );


static void work_a_0888351046_1516540902_p_0(char *t0)
{
    char t13[16];
    char *t1;
    char *t2;
    int t3;
    char *t4;
    char *t5;
    int t6;
    unsigned char t7;
    int t8;
    char *t9;
    int t10;
    int t11;
    char *t12;
    char *t14;

LAB0:    xsi_set_current_line(39, ng0);
    t1 = (t0 + 1032U);
    t2 = *((char **)t1);
    t1 = (t0 + 5588U);
    t3 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t2, t1);
    t4 = (t0 + 1768U);
    t5 = *((char **)t4);
    t4 = (t5 + 0);
    *((int *)t4) = t3;
    xsi_set_current_line(40, ng0);
    t1 = (t0 + 1192U);
    t2 = *((char **)t1);
    t1 = (t0 + 5604U);
    t3 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t2, t1);
    t4 = (t0 + 1888U);
    t5 = *((char **)t4);
    t4 = (t5 + 0);
    *((int *)t4) = t3;
    xsi_set_current_line(41, ng0);
    t1 = (t0 + 1768U);
    t2 = *((char **)t1);
    t3 = *((int *)t2);
    t1 = (t0 + 1888U);
    t4 = *((char **)t1);
    t6 = *((int *)t4);
    t7 = (t3 >= t6);
    if (t7 != 0)
        goto LAB2;

LAB4:    xsi_set_current_line(44, ng0);
    t1 = (t0 + 1888U);
    t2 = *((char **)t1);
    t3 = *((int *)t2);
    t1 = (t0 + 1768U);
    t4 = *((char **)t1);
    t6 = *((int *)t4);
    t8 = (t3 - t6);
    t1 = (t0 + 2008U);
    t5 = *((char **)t1);
    t1 = (t5 + 0);
    *((int *)t1) = t8;

LAB3:    xsi_set_current_line(46, ng0);
    t1 = (t0 + 2008U);
    t2 = *((char **)t1);
    t3 = *((int *)t2);
    t1 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t13, t3, 8);
    t4 = (t0 + 3392);
    t5 = (t4 + 56U);
    t9 = *((char **)t5);
    t12 = (t9 + 56U);
    t14 = *((char **)t12);
    memcpy(t14, t1, 8U);
    xsi_driver_first_trans_fast_port(t4);
    t1 = (t0 + 3312);
    *((int *)t1) = 1;

LAB1:    return;
LAB2:    xsi_set_current_line(42, ng0);
    t1 = (t0 + 1768U);
    t5 = *((char **)t1);
    t8 = *((int *)t5);
    t1 = (t0 + 1888U);
    t9 = *((char **)t1);
    t10 = *((int *)t9);
    t11 = (t8 - t10);
    t1 = (t0 + 2008U);
    t12 = *((char **)t1);
    t1 = (t12 + 0);
    *((int *)t1) = t11;
    goto LAB3;

}


extern void work_a_0888351046_1516540902_init()
{
	static char *pe[] = {(void *)work_a_0888351046_1516540902_p_0};
	xsi_register_didat("work_a_0888351046_1516540902", "isim/face_id_regression_tb_isim_beh.exe.sim/work/a_0888351046_1516540902.didat");
	xsi_register_executes(pe);
}
