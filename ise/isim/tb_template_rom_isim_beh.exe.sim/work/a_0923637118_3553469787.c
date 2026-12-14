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
extern char *STD_TEXTIO;
static const char *ng1 = "probe";
extern char *STD_STANDARD;
static const char *ng3 = "Function nibble ended without a return statement";
static const char *ng4 = "C:/Users/aria/Desktop/uni-codes/face_id_ise/tb/tb_template_rom.vhd";
extern char *IEEE_P_2592010699;
extern char *IEEE_P_1242562249;
extern char *WORK_P_0715333819;

int ieee_p_1242562249_sub_1657552908_1035706684(char *, char *, char *);
char *ieee_p_1242562249_sub_180853171_1035706684(char *, char *, int , int );
unsigned char ieee_p_2592010699_sub_1690584930_503743352(char *, unsigned char );
unsigned char ieee_p_2592010699_sub_1744673427_503743352(char *, char *, unsigned int , unsigned int );
int work_a_0923637118_3553469787_sub_424647233_3828004442(char *, unsigned char , char *, char *);


void work_a_0923637118_3553469787_sub_1258083459_3396091961(char *t0, char *t1, char *t2, char *t3, char *t4, char *t5)
{
    char t6[256];
    char t7[48];
    char t8[16];
    char t18[8];
    char t24[8];
    char t43[16];
    char t44[16];
    char *t9;
    char *t10;
    int t11;
    unsigned int t12;
    char *t13;
    char *t14;
    char *t15;
    char *t16;
    char *t17;
    char *t19;
    char *t20;
    char *t21;
    char *t22;
    char *t23;
    char *t25;
    char *t26;
    char *t27;
    unsigned char t28;
    char *t29;
    char *t30;
    char *t31;
    char *t32;
    char *t33;
    char *t34;
    char *t35;
    int t36;
    unsigned char t37;
    unsigned int t39;
    unsigned int t40;
    unsigned int t41;
    unsigned int t42;
    unsigned char t45;
    unsigned int t46;

LAB0:    t9 = (t8 + 0U);
    t10 = (t9 + 0U);
    *((int *)t10) = 1;
    t10 = (t9 + 4U);
    *((int *)t10) = 256;
    t10 = (t9 + 8U);
    *((int *)t10) = 1;
    t11 = (256 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t10 = (t9 + 12U);
    *((unsigned int *)t10) = t12;
    t10 = ((STD_TEXTIO) + 3440);
    t13 = (t6 + 4U);
    t14 = xsi_create_file_variable_in_buffer(0, ng1, t10, 0, 0, 1);
    *((char **)t13) = t14;
    t15 = (t6 + 12U);
    t16 = ((STD_STANDARD) + 1312);
    t17 = (t15 + 88U);
    *((char **)t17) = t16;
    t19 = (t15 + 56U);
    *((char **)t19) = t18;
    xsi_type_set_default_value(t16, t18, 0);
    t20 = (t15 + 80U);
    *((unsigned int *)t20) = 1U;
    t21 = (t6 + 132U);
    t22 = ((STD_STANDARD) + 0);
    t23 = (t21 + 88U);
    *((char **)t23) = t22;
    t25 = (t21 + 56U);
    *((char **)t25) = t24;
    *((unsigned char *)t24) = (unsigned char)0;
    t26 = (t21 + 80U);
    *((unsigned int *)t26) = 1U;
    t27 = (t7 + 4U);
    t28 = (t2 != 0);
    if (t28 == 1)
        goto LAB3;

LAB2:    t29 = (t7 + 12U);
    *((char **)t29) = t3;
    t30 = (t7 + 20U);
    *((char **)t30) = t4;
    t31 = (t7 + 28U);
    *((char **)t31) = t8;
    t32 = (t7 + 36U);
    *((char **)t32) = t5;
    t33 = (t3 + 12U);
    t12 = *((unsigned int *)t33);
    t34 = (t0 + 2288U);
    t35 = *((char **)t34);
    t36 = *((int *)t35);
    t37 = (t12 <= t36);
    if (t37 == 0)
        goto LAB4;

LAB5:    t9 = xsi_get_transient_memory(256U);
    memset(t9, 0, 256U);
    t10 = t9;
    memset(t10, (unsigned char)32, 256U);
    t13 = (t4 + 0);
    memcpy(t13, t9, 256U);
    t9 = (t5 + 0);
    *((int *)t9) = 0;
    t9 = (t15 + 56U);
    t10 = *((char **)t9);
    t9 = (t6 + 4U);
    t13 = *((char **)t9);
    t28 = std_textio_file_open2(t13, t2, t3, (unsigned char)0);
    *((unsigned char *)t10) = t28;
    t9 = (t15 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    t37 = (t28 == (unsigned char)0);
    if (t37 != 0)
        goto LAB6;

LAB8:
LAB7:    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    t37 = (!(t28));
    if (t37 != 0)
        goto LAB9;

LAB11:
LAB10:    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    t37 = (!(t28));
    if (t37 != 0)
        goto LAB15;

LAB17:
LAB16:    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    if (t28 == 0)
        goto LAB21;

LAB22:
LAB1:    t9 = (t6 + 4U);
    t10 = *((char **)t9);
    xsi_delete_file_variable(t10);
    return;
LAB3:    *((char **)t27) = t2;
    goto LAB2;

LAB4:    t34 = (t0 + 8864);
    xsi_report(t34, 30U, (unsigned char)3);
    goto LAB5;

LAB6:    t9 = (t6 + 4U);
    t13 = *((char **)t9);
    std_textio_file_close(t13);
    t12 = (1 - 1);
    t9 = (t3 + 12U);
    t39 = *((unsigned int *)t9);
    xsi_vhdl_check_range_of_slice(1, 256, 1, 1, t39, 1);
    t40 = (t12 * 1U);
    t41 = (0 + t40);
    t10 = (t4 + t41);
    t13 = (t3 + 12U);
    t42 = *((unsigned int *)t13);
    t42 = (t42 * 1U);
    memcpy(t10, t2, t42);
    t9 = (t3 + 12U);
    t12 = *((unsigned int *)t9);
    t10 = (t5 + 0);
    *((int *)t10) = t12;
    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t9 = (t10 + 0);
    *((unsigned char *)t9) = (unsigned char)1;
    goto LAB7;

LAB9:    t9 = (t15 + 56U);
    t13 = *((char **)t9);
    t9 = (t6 + 4U);
    t14 = *((char **)t9);
    t16 = (t0 + 8894);
    t20 = ((STD_STANDARD) + 1008);
    t22 = (t44 + 0U);
    t23 = (t22 + 0U);
    *((int *)t23) = 1;
    t23 = (t22 + 4U);
    *((int *)t23) = 3;
    t23 = (t22 + 8U);
    *((int *)t23) = 1;
    t11 = (3 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t23 = (t22 + 12U);
    *((unsigned int *)t23) = t12;
    t19 = xsi_base_array_concat(t19, t43, t20, (char)97, t16, t44, (char)97, t2, t3, (char)101);
    t45 = std_textio_file_open2(t14, t19, t43, (unsigned char)0);
    *((unsigned char *)t13) = t45;
    t9 = (t15 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    t37 = (t28 == (unsigned char)0);
    if (t37 != 0)
        goto LAB12;

LAB14:
LAB13:    goto LAB10;

LAB12:    t9 = (t6 + 4U);
    t13 = *((char **)t9);
    std_textio_file_close(t13);
    t9 = (t0 + 8897);
    t14 = ((STD_STANDARD) + 1008);
    t16 = (t44 + 0U);
    t17 = (t16 + 0U);
    *((int *)t17) = 1;
    t17 = (t16 + 4U);
    *((int *)t17) = 3;
    t17 = (t16 + 8U);
    *((int *)t17) = 1;
    t11 = (3 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t17 = (t16 + 12U);
    *((unsigned int *)t17) = t12;
    t13 = xsi_base_array_concat(t13, t43, t14, (char)97, t9, t44, (char)97, t2, t3, (char)101);
    t12 = (1 - 1);
    t17 = (t3 + 12U);
    t39 = *((unsigned int *)t17);
    t36 = (3 + t39);
    xsi_vhdl_check_range_of_slice(1, 256, 1, 1, t36, 1);
    t40 = (t12 * 1U);
    t41 = (0 + t40);
    t19 = (t4 + t41);
    t20 = (t3 + 12U);
    t42 = *((unsigned int *)t20);
    t42 = (t42 * 1U);
    t46 = (3U + t42);
    memcpy(t19, t13, t46);
    t9 = (t3 + 12U);
    t12 = *((unsigned int *)t9);
    t11 = (3 + t12);
    t10 = (t5 + 0);
    *((int *)t10) = t11;
    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t9 = (t10 + 0);
    *((unsigned char *)t9) = (unsigned char)1;
    goto LAB13;

LAB15:    t9 = (t15 + 56U);
    t13 = *((char **)t9);
    t9 = (t6 + 4U);
    t14 = *((char **)t9);
    t16 = (t0 + 8900);
    t20 = ((STD_STANDARD) + 1008);
    t22 = (t44 + 0U);
    t23 = (t22 + 0U);
    *((int *)t23) = 1;
    t23 = (t22 + 4U);
    *((int *)t23) = 6;
    t23 = (t22 + 8U);
    *((int *)t23) = 1;
    t11 = (6 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t23 = (t22 + 12U);
    *((unsigned int *)t23) = t12;
    t19 = xsi_base_array_concat(t19, t43, t20, (char)97, t16, t44, (char)97, t2, t3, (char)101);
    t45 = std_textio_file_open2(t14, t19, t43, (unsigned char)0);
    *((unsigned char *)t13) = t45;
    t9 = (t15 + 56U);
    t10 = *((char **)t9);
    t28 = *((unsigned char *)t10);
    t37 = (t28 == (unsigned char)0);
    if (t37 != 0)
        goto LAB18;

LAB20:
LAB19:    goto LAB16;

LAB18:    t9 = (t6 + 4U);
    t13 = *((char **)t9);
    std_textio_file_close(t13);
    t9 = (t0 + 8906);
    t14 = ((STD_STANDARD) + 1008);
    t16 = (t44 + 0U);
    t17 = (t16 + 0U);
    *((int *)t17) = 1;
    t17 = (t16 + 4U);
    *((int *)t17) = 6;
    t17 = (t16 + 8U);
    *((int *)t17) = 1;
    t11 = (6 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t17 = (t16 + 12U);
    *((unsigned int *)t17) = t12;
    t13 = xsi_base_array_concat(t13, t43, t14, (char)97, t9, t44, (char)97, t2, t3, (char)101);
    t12 = (1 - 1);
    t17 = (t3 + 12U);
    t39 = *((unsigned int *)t17);
    t36 = (6 + t39);
    xsi_vhdl_check_range_of_slice(1, 256, 1, 1, t36, 1);
    t40 = (t12 * 1U);
    t41 = (0 + t40);
    t19 = (t4 + t41);
    t20 = (t3 + 12U);
    t42 = *((unsigned int *)t20);
    t42 = (t42 * 1U);
    t46 = (6U + t42);
    memcpy(t19, t13, t46);
    t9 = (t3 + 12U);
    t12 = *((unsigned int *)t9);
    t11 = (6 + t12);
    t10 = (t5 + 0);
    *((int *)t10) = t11;
    t9 = (t21 + 56U);
    t10 = *((char **)t9);
    t9 = (t10 + 0);
    *((unsigned char *)t9) = (unsigned char)1;
    goto LAB19;

LAB21:    t9 = (t0 + 8912);
    t16 = ((STD_STANDARD) + 1008);
    t17 = (t44 + 0U);
    t19 = (t17 + 0U);
    *((int *)t19) = 1;
    t19 = (t17 + 4U);
    *((int *)t19) = 29;
    t19 = (t17 + 8U);
    *((int *)t19) = 1;
    t11 = (29 - 1);
    t12 = (t11 * 1);
    t12 = (t12 + 1);
    t19 = (t17 + 12U);
    *((unsigned int *)t19) = t12;
    t14 = xsi_base_array_concat(t14, t43, t16, (char)97, t9, t44, (char)97, t2, t3, (char)101);
    t19 = (t3 + 12U);
    t12 = *((unsigned int *)t19);
    t12 = (t12 * 1U);
    t39 = (29U + t12);
    xsi_report(t14, t39, (unsigned char)3);
    goto LAB22;

}

int work_a_0923637118_3553469787_sub_3494266760_3396091961(char *t1, char *t2, char *t3)
{
    char t4[8];
    char t5[24];
    char t17[16];
    char t19[16];
    int t0;
    char *t6;
    unsigned char t7;
    char *t8;
    char *t9;
    unsigned int t10;
    unsigned char t11;
    char *t12;
    char *t13;
    char *t14;
    char *t15;
    char *t16;
    char *t18;
    char *t20;
    char *t21;
    int t22;
    unsigned int t23;
    char *t24;
    char *t25;
    unsigned int t26;
    int t27;
    int t28;
    int t29;
    int t30;
    int t31;
    int t32;
    int t33;
    int t34;
    int t35;
    int t36;
    unsigned int t37;
    int t38;
    unsigned int t39;
    unsigned int t40;
    int t41;
    int t42;

LAB0:    t6 = (t5 + 4U);
    t7 = (t2 != 0);
    if (t7 == 1)
        goto LAB3;

LAB2:    t8 = (t5 + 12U);
    *((char **)t8) = t3;
    t9 = (t3 + 12U);
    t10 = *((unsigned int *)t9);
    t11 = (t10 >= 2);
    if (t11 == 0)
        goto LAB4;

LAB5:    t9 = (t3 + 0U);
    t22 = *((int *)t9);
    t12 = (t3 + 0U);
    t27 = *((int *)t12);
    t13 = (t3 + 8U);
    t28 = *((int *)t13);
    t29 = (t22 - t27);
    t10 = (t29 * t28);
    t23 = (1U * t10);
    t26 = (0 + t23);
    t14 = (t2 + t26);
    t7 = *((unsigned char *)t14);
    t30 = work_a_0923637118_3553469787_sub_424647233_3828004442(t1, t7, t4, t5);
    t31 = (t30 * 16);
    t15 = (t3 + 0U);
    t32 = *((int *)t15);
    t33 = (t32 + 1);
    t16 = (t3 + 0U);
    t34 = *((int *)t16);
    t18 = (t3 + 8U);
    t35 = *((int *)t18);
    t36 = (t33 - t34);
    t37 = (t36 * t35);
    t20 = (t3 + 4U);
    t38 = *((int *)t20);
    xsi_vhdl_check_range_of_index(t34, t38, t35, t33);
    t39 = (1U * t37);
    t40 = (0 + t39);
    t21 = (t2 + t40);
    t11 = *((unsigned char *)t21);
    t41 = work_a_0923637118_3553469787_sub_424647233_3828004442(t1, t11, t4, t5);
    t42 = (t31 + t41);
    t0 = t42;

LAB1:    return t0;
LAB3:    *((char **)t6) = t2;
    goto LAB2;

LAB4:    t12 = (t1 + 8941);
    t14 = (t1 + 8976);
    t18 = ((STD_STANDARD) + 1008);
    t20 = (t19 + 0U);
    t21 = (t20 + 0U);
    *((int *)t21) = 1;
    t21 = (t20 + 4U);
    *((int *)t21) = 35;
    t21 = (t20 + 8U);
    *((int *)t21) = 1;
    t22 = (35 - 1);
    t23 = (t22 * 1);
    t23 = (t23 + 1);
    t21 = (t20 + 12U);
    *((unsigned int *)t21) = t23;
    t21 = (t1 + 8356U);
    t16 = xsi_base_array_concat(t16, t17, t18, (char)97, t12, t19, (char)97, t14, t21, (char)101);
    t24 = (t1 + 8356U);
    t25 = (t24 + 12U);
    t23 = *((unsigned int *)t25);
    t23 = (t23 * 1U);
    t26 = (35U + t23);
    xsi_report(t16, t26, (unsigned char)3);
    goto LAB5;

LAB6:;
}

int work_a_0923637118_3553469787_sub_424647233_3828004442(char *t1, unsigned char t2, char *t3, char *t4)
{
    char t6[8];
    int t0;
    char *t7;
    char *t8;
    int t9;
    int t10;
    static char *nl0[] = {&&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB3, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB4, &&LAB4, &&LAB4, &&LAB4, &&LAB4, &&LAB4, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB5, &&LAB5, &&LAB5, &&LAB5, &&LAB5, &&LAB5, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6, &&LAB6};

LAB0:    t7 = (t6 + 4U);
    *((unsigned char *)t7) = t2;
    t8 = (char *)((nl0) + t2);
    goto **((char **)t8);

LAB2:    xsi_error(ng3);
    t0 = 0;

LAB1:    return t0;
LAB3:    t9 = ((((int)(t2))) - (((int)((unsigned char)48))));
    t0 = t9;
    goto LAB1;

LAB4:    t9 = ((((int)(t2))) - (((int)((unsigned char)65))));
    t10 = (t9 + 10);
    t0 = t10;
    goto LAB1;

LAB5:    t9 = ((((int)(t2))) - (((int)((unsigned char)97))));
    t10 = (t9 + 10);
    t0 = t10;
    goto LAB1;

LAB6:    t9 = (-(1));
    t0 = t9;
    goto LAB1;

LAB7:    goto LAB2;

LAB8:    goto LAB2;

LAB9:    goto LAB2;

LAB10:    goto LAB2;

}

static void work_a_0923637118_3553469787_p_0(char *t0)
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

LAB0:    xsi_set_current_line(107, ng4);

LAB3:    t1 = (t0 + 1928U);
    t2 = *((char **)t1);
    t3 = *((int64 *)t2);
    t1 = (t0 + 1032U);
    t4 = *((char **)t1);
    t5 = *((unsigned char *)t4);
    t6 = ieee_p_2592010699_sub_1690584930_503743352(IEEE_P_2592010699, t5);
    t1 = (t0 + 4984);
    t7 = (t1 + 56U);
    t8 = *((char **)t7);
    t9 = (t8 + 56U);
    t10 = *((char **)t9);
    *((unsigned char *)t10) = t6;
    xsi_driver_first_trans_delta(t1, 0U, 1, t3);
    t11 = (t0 + 4984);
    xsi_driver_intertial_reject(t11, t3, t3);

LAB2:    t12 = (t0 + 4904);
    *((int *)t12) = 1;

LAB1:    return;
LAB4:    goto LAB2;

}

void work_a_0923637118_3553469787_sub_2033424711_826851393(char *t0, char *t1)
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

void work_a_0923637118_3553469787_sub_2352827366_826851393(char *t0, char *t1, int t2, int t3, char *t4, char *t5)
{
    char t7[32];
    char t13[16];
    char t26[16];
    char t28[16];
    char t30[16];
    char t33[16];
    char t37[16];
    char t42[16];
    char t44[16];
    char t48[16];
    char t54[16];
    char t59[16];
    char t61[16];
    char t65[16];
    char t69[16];
    char *t8;
    char *t9;
    char *t10;
    unsigned char t11;
    char *t12;
    char *t14;
    char *t15;
    char *t16;
    char *t17;
    char *t18;
    char *t19;
    char *t20;
    char *t21;
    unsigned int t22;
    int t23;
    int t24;
    int t25;
    char *t27;
    char *t29;
    char *t31;
    char *t32;
    char *t34;
    char *t35;
    char *t36;
    char *t38;
    char *t39;
    char *t41;
    char *t43;
    char *t45;
    char *t46;
    int t47;
    char *t49;
    char *t50;
    int t51;
    char *t52;
    char *t53;
    char *t55;
    char *t56;
    char *t58;
    char *t60;
    char *t62;
    char *t63;
    int t64;
    char *t66;
    char *t67;
    char *t68;
    char *t70;
    char *t71;
    unsigned int t72;
    unsigned int t73;
    char *t74;
    unsigned int t75;
    unsigned int t76;
    unsigned int t77;
    char *t78;
    unsigned int t79;
    unsigned int t80;
    unsigned int t81;
    char *t82;
    unsigned int t83;
    unsigned int t84;

LAB0:    t8 = (t7 + 4U);
    *((int *)t8) = t2;
    t9 = (t7 + 8U);
    *((int *)t9) = t3;
    t10 = (t7 + 12U);
    t11 = (t4 != 0);
    if (t11 == 1)
        goto LAB3;

LAB2:    t12 = (t7 + 20U);
    *((char **)t12) = t5;
    t14 = ieee_p_1242562249_sub_180853171_1035706684(IEEE_P_1242562249, t13, t2, 16);
    t15 = (t0 + 5112);
    t16 = (t15 + 56U);
    t17 = *((char **)t16);
    t18 = (t17 + 56U);
    t19 = *((char **)t18);
    t20 = (t0 + 8388U);
    t21 = (t20 + 12U);
    t22 = *((unsigned int *)t21);
    t22 = (t22 * 1U);
    memcpy(t19, t14, t22);
    xsi_driver_first_trans_fast(t15);
    work_a_0923637118_3553469787_sub_2033424711_826851393(t0, t1);
    t14 = (t0 + 1512U);
    t15 = *((char **)t14);
    t14 = (t0 + 8404U);
    t23 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t15, t14);
    t16 = (t0 + 2528U);
    t17 = *((char **)t16);
    t16 = (t17 + 0);
    *((int *)t16) = t23;
    t14 = (t0 + 2528U);
    t15 = *((char **)t14);
    t23 = *((int *)t15);
    t11 = (t23 != t3);
    if (t11 != 0)
        goto LAB4;

LAB6:
LAB5:
LAB1:    return;
LAB3:    *((char **)t10) = t4;
    goto LAB2;

LAB4:    t14 = (t0 + 2648U);
    t16 = *((char **)t14);
    t24 = *((int *)t16);
    t25 = (t24 + 1);
    t14 = (t0 + 2648U);
    t17 = *((char **)t14);
    t14 = (t17 + 0);
    *((int *)t14) = t25;
    t14 = (t0 + 2648U);
    t15 = *((char **)t14);
    t23 = *((int *)t15);
    t11 = (t23 <= 8);
    if (t11 != 0)
        goto LAB7;

LAB9:
LAB8:    goto LAB5;

LAB7:    t14 = (t0 + 8994);
    t18 = ((STD_STANDARD) + 1008);
    t19 = (t26 + 0U);
    t20 = (t19 + 0U);
    *((int *)t20) = 1;
    t20 = (t19 + 4U);
    *((int *)t20) = 6;
    t20 = (t19 + 8U);
    *((int *)t20) = 1;
    t24 = (6 - 1);
    t22 = (t24 * 1);
    t22 = (t22 + 1);
    t20 = (t19 + 12U);
    *((unsigned int *)t20) = t22;
    t17 = xsi_base_array_concat(t17, t13, t18, (char)97, t14, t26, (char)97, t4, t5, (char)101);
    t20 = (t0 + 9000);
    t29 = ((STD_STANDARD) + 1008);
    t31 = (t30 + 0U);
    t32 = (t31 + 0U);
    *((int *)t32) = 1;
    t32 = (t31 + 4U);
    *((int *)t32) = 6;
    t32 = (t31 + 8U);
    *((int *)t32) = 1;
    t25 = (6 - 1);
    t22 = (t25 * 1);
    t22 = (t22 + 1);
    t32 = (t31 + 12U);
    *((unsigned int *)t32) = t22;
    t27 = xsi_base_array_concat(t27, t28, t29, (char)97, t17, t13, (char)97, t20, t30, (char)101);
    t32 = ((STD_STANDARD) + 384);
    t34 = xsi_int_to_mem(t2);
    t35 = xsi_string_variable_get_image(t33, t32, t34);
    t38 = ((STD_STANDARD) + 1008);
    t36 = xsi_base_array_concat(t36, t37, t38, (char)97, t27, t28, (char)97, t35, t33, (char)101);
    t39 = (t0 + 9006);
    t43 = ((STD_STANDARD) + 1008);
    t45 = (t44 + 0U);
    t46 = (t45 + 0U);
    *((int *)t46) = 1;
    t46 = (t45 + 4U);
    *((int *)t46) = 5;
    t46 = (t45 + 8U);
    *((int *)t46) = 1;
    t47 = (5 - 1);
    t22 = (t47 * 1);
    t22 = (t22 + 1);
    t46 = (t45 + 12U);
    *((unsigned int *)t46) = t22;
    t41 = xsi_base_array_concat(t41, t42, t43, (char)97, t36, t37, (char)97, t39, t44, (char)101);
    t46 = ((STD_STANDARD) + 384);
    t49 = (t0 + 2528U);
    t50 = *((char **)t49);
    t51 = *((int *)t50);
    t49 = xsi_int_to_mem(t51);
    t52 = xsi_string_variable_get_image(t48, t46, t49);
    t55 = ((STD_STANDARD) + 1008);
    t53 = xsi_base_array_concat(t53, t54, t55, (char)97, t41, t42, (char)97, t52, t48, (char)101);
    t56 = (t0 + 9011);
    t60 = ((STD_STANDARD) + 1008);
    t62 = (t61 + 0U);
    t63 = (t62 + 0U);
    *((int *)t63) = 1;
    t63 = (t62 + 4U);
    *((int *)t63) = 11;
    t63 = (t62 + 8U);
    *((int *)t63) = 1;
    t64 = (11 - 1);
    t22 = (t64 * 1);
    t22 = (t22 + 1);
    t63 = (t62 + 12U);
    *((unsigned int *)t63) = t22;
    t58 = xsi_base_array_concat(t58, t59, t60, (char)97, t53, t54, (char)97, t56, t61, (char)101);
    t63 = ((STD_STANDARD) + 384);
    t66 = xsi_int_to_mem(t3);
    t67 = xsi_string_variable_get_image(t65, t63, t66);
    t70 = ((STD_STANDARD) + 1008);
    t68 = xsi_base_array_concat(t68, t69, t70, (char)97, t58, t59, (char)97, t67, t65, (char)101);
    t71 = (t5 + 12U);
    t22 = *((unsigned int *)t71);
    t22 = (t22 * 1U);
    t72 = (6U + t22);
    t73 = (t72 + 6U);
    t74 = (t33 + 12U);
    t75 = *((unsigned int *)t74);
    t76 = (t73 + t75);
    t77 = (t76 + 5U);
    t78 = (t48 + 12U);
    t79 = *((unsigned int *)t78);
    t80 = (t77 + t79);
    t81 = (t80 + 11U);
    t82 = (t65 + 12U);
    t83 = *((unsigned int *)t82);
    t84 = (t81 + t83);
    xsi_report(t68, t84, (unsigned char)2);
    goto LAB8;

}

static void work_a_0923637118_3553469787_p_1(char *t0)
{
    char t10[24];
    char t16[16];
    char t23[16];
    char t35[16];
    char t37[16];
    char t39[16];
    char t44[16];
    char t50[16];
    char t52[16];
    char *t1;
    char *t2;
    char *t3;
    char *t4;
    char *t5;
    char *t6;
    int t7;
    unsigned char t8;
    int t9;
    char *t11;
    char *t12;
    unsigned int t13;
    unsigned int t14;
    unsigned int t15;
    int t17;
    unsigned int t18;
    int t19;
    unsigned int t20;
    unsigned int t21;
    unsigned int t22;
    char *t24;
    int t25;
    int t26;
    int t27;
    int t28;
    int t29;
    int t30;
    char *t31;
    char *t32;
    char *t33;
    int t34;
    char *t36;
    char *t38;
    char *t40;
    char *t41;
    char *t43;
    char *t45;
    char *t46;
    char *t47;
    char *t49;
    char *t51;
    char *t53;
    char *t54;

LAB0:    t1 = (t0 + 4584U);
    t2 = *((char **)t1);
    if (t2 == 0)
        goto LAB2;

LAB3:    goto *t2;

LAB2:    xsi_set_current_line(146, ng4);
    t2 = (t0 + 5048);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)3;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(147, ng4);
    t2 = (t0 + 4392);
    work_a_0923637118_3553469787_sub_2033424711_826851393(t0, t2);
    xsi_set_current_line(148, ng4);
    t2 = (t0 + 1512U);
    t3 = *((char **)t2);
    t2 = (t0 + 8404U);
    t7 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t2);
    t8 = (t7 != 0);
    if (t8 != 0)
        goto LAB4;

LAB6:
LAB5:    xsi_set_current_line(152, ng4);
    t2 = (t0 + 5048);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    *((unsigned char *)t6) = (unsigned char)2;
    xsi_driver_first_trans_fast(t2);
    xsi_set_current_line(154, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 9071);
    memcpy(t10, t3, 18U);
    t5 = (t0 + 8356U);
    t6 = (t0 + 2768U);
    t11 = *((char **)t6);
    t6 = (t0 + 2888U);
    t12 = *((char **)t6);
    t6 = (t12 + 0);
    work_a_0923637118_3553469787_sub_1258083459_3396091961(t0, t2, t10, t5, t11, t6);
    xsi_set_current_line(155, ng4);
    t2 = (t0 + 3216U);
    t3 = (t0 + 2768U);
    t4 = *((char **)t3);
    t13 = (1 - 1);
    t3 = (t0 + 2888U);
    t5 = *((char **)t3);
    t7 = *((int *)t5);
    xsi_vhdl_check_range_of_slice(1, 256, 1, 1, t7, 1);
    t14 = (t13 * 1U);
    t15 = (0 + t14);
    t3 = (t4 + t15);
    t6 = (t0 + 2888U);
    t11 = *((char **)t6);
    t9 = *((int *)t11);
    t6 = (t16 + 0U);
    t12 = (t6 + 0U);
    *((int *)t12) = 1;
    t12 = (t6 + 4U);
    *((int *)t12) = t9;
    t12 = (t6 + 8U);
    *((int *)t12) = 1;
    t17 = (t9 - 1);
    t18 = (t17 * 1);
    t18 = (t18 + 1);
    t12 = (t6 + 12U);
    *((unsigned int *)t12) = t18;
    std_textio_file_open1(t2, t3, t16, (unsigned char)0);
    xsi_set_current_line(156, ng4);
    t2 = (t0 + 2048U);
    t3 = *((char **)t2);
    t7 = *((int *)t3);
    t9 = (t7 - 1);
    t2 = (t0 + 9089);
    *((int *)t2) = 0;
    t4 = (t0 + 9093);
    *((int *)t4) = t9;
    t17 = 0;
    t19 = t9;

LAB7:    if (t17 <= t19)
        goto LAB8;

LAB10:    xsi_set_current_line(163, ng4);
    t2 = (t0 + 3216U);
    std_textio_file_close(t2);
    xsi_set_current_line(166, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 2048U);
    t4 = *((char **)t3);
    t7 = *((int *)t4);
    t3 = (t0 + 9114);
    t6 = (t16 + 0U);
    t11 = (t6 + 0U);
    *((int *)t11) = 1;
    t11 = (t6 + 4U);
    *((int *)t11) = 12;
    t11 = (t6 + 8U);
    *((int *)t11) = 1;
    t9 = (12 - 1);
    t13 = (t9 * 1);
    t13 = (t13 + 1);
    t11 = (t6 + 12U);
    *((unsigned int *)t11) = t13;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, t7, 0, t3, t16);
    xsi_set_current_line(167, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 2168U);
    t4 = *((char **)t3);
    t7 = *((int *)t4);
    t3 = (t0 + 9126);
    t6 = (t16 + 0U);
    t11 = (t6 + 0U);
    *((int *)t11) = 1;
    t11 = (t6 + 4U);
    *((int *)t11) = 27;
    t11 = (t6 + 8U);
    *((int *)t11) = 1;
    t9 = (27 - 1);
    t13 = (t9 * 1);
    t13 = (t13 + 1);
    t11 = (t6 + 12U);
    *((unsigned int *)t11) = t13;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, t7, 0, t3, t16);
    xsi_set_current_line(170, ng4);
    t2 = (t0 + 4392);
    t3 = ((WORK_P_0715333819) + 2008U);
    t4 = *((char **)t3);
    t7 = (0 - 0);
    t13 = (t7 * 1);
    t14 = (8U * t13);
    t9 = (0 - 0);
    t15 = (t9 * 1);
    t18 = (2048U * t15);
    t20 = (0 + t18);
    t21 = (t20 + t14);
    t3 = (t4 + t21);
    t5 = (t16 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 7;
    t6 = (t5 + 4U);
    *((int *)t6) = 0;
    t6 = (t5 + 8U);
    *((int *)t6) = -1;
    t17 = (0 - 7);
    t22 = (t17 * -1);
    t22 = (t22 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t22;
    t19 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t16);
    t6 = (t0 + 9153);
    t12 = (t23 + 0U);
    t24 = (t12 + 0U);
    *((int *)t24) = 1;
    t24 = (t12 + 4U);
    *((int *)t24) = 10;
    t24 = (t12 + 8U);
    *((int *)t24) = 1;
    t25 = (10 - 1);
    t22 = (t25 * 1);
    t22 = (t22 + 1);
    t24 = (t12 + 12U);
    *((unsigned int *)t24) = t22;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, 0, t19, t6, t23);
    xsi_set_current_line(171, ng4);
    t2 = (t0 + 4392);
    t3 = ((WORK_P_0715333819) + 2008U);
    t4 = *((char **)t3);
    t7 = (0 - 0);
    t13 = (t7 * 1);
    t14 = (8U * t13);
    t9 = (1 - 0);
    t15 = (t9 * 1);
    t18 = (2048U * t15);
    t20 = (0 + t18);
    t21 = (t20 + t14);
    t3 = (t4 + t21);
    t5 = (t16 + 0U);
    t6 = (t5 + 0U);
    *((int *)t6) = 7;
    t6 = (t5 + 4U);
    *((int *)t6) = 0;
    t6 = (t5 + 8U);
    *((int *)t6) = -1;
    t17 = (0 - 7);
    t22 = (t17 * -1);
    t22 = (t22 + 1);
    t6 = (t5 + 12U);
    *((unsigned int *)t6) = t22;
    t19 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t16);
    t6 = (t0 + 9163);
    t12 = (t23 + 0U);
    t24 = (t12 + 0U);
    *((int *)t24) = 1;
    t24 = (t12 + 4U);
    *((int *)t24) = 15;
    t24 = (t12 + 8U);
    *((int *)t24) = 1;
    t25 = (15 - 1);
    t22 = (t25 * 1);
    t22 = (t22 + 1);
    t24 = (t12 + 12U);
    *((unsigned int *)t24) = t22;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, 256, t19, t6, t23);
    xsi_set_current_line(172, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 2048U);
    t4 = *((char **)t3);
    t7 = *((int *)t4);
    t9 = (t7 - 1);
    t3 = ((WORK_P_0715333819) + 2008U);
    t5 = *((char **)t3);
    t3 = ((WORK_P_0715333819) + 1288U);
    t6 = *((char **)t3);
    t17 = *((int *)t6);
    t19 = (t17 - 1);
    t25 = (t19 - 0);
    t13 = (t25 * 1);
    t14 = (8U * t13);
    t3 = ((WORK_P_0715333819) + 1648U);
    t11 = *((char **)t3);
    t26 = *((int *)t11);
    t27 = (t26 - 1);
    t28 = (t27 - 0);
    t15 = (t28 * 1);
    t18 = (2048U * t15);
    t20 = (0 + t18);
    t21 = (t20 + t14);
    t3 = (t5 + t21);
    t12 = (t16 + 0U);
    t24 = (t12 + 0U);
    *((int *)t24) = 7;
    t24 = (t12 + 4U);
    *((int *)t24) = 0;
    t24 = (t12 + 8U);
    *((int *)t24) = -1;
    t29 = (0 - 7);
    t22 = (t29 * -1);
    t22 = (t22 + 1);
    t24 = (t12 + 12U);
    *((unsigned int *)t24) = t22;
    t30 = ieee_p_1242562249_sub_1657552908_1035706684(IEEE_P_1242562249, t3, t16);
    t24 = (t0 + 9178);
    t32 = (t23 + 0U);
    t33 = (t32 + 0U);
    *((int *)t33) = 1;
    t33 = (t32 + 4U);
    *((int *)t33) = 9;
    t33 = (t32 + 8U);
    *((int *)t33) = 1;
    t34 = (9 - 1);
    t22 = (t34 * 1);
    t22 = (t22 + 1);
    t33 = (t32 + 12U);
    *((unsigned int *)t33) = t22;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, t9, t30, t24, t23);
    xsi_set_current_line(176, ng4);
    t2 = (t0 + 2648U);
    t3 = *((char **)t2);
    t7 = *((int *)t3);
    t8 = (t7 == 0);
    if (t8 == 0)
        goto LAB13;

LAB14:    xsi_set_current_line(179, ng4);
    t2 = (t0 + 9219);
    t4 = ((STD_STANDARD) + 384);
    t5 = (t0 + 2048U);
    t6 = *((char **)t5);
    t7 = *((int *)t6);
    t5 = xsi_int_to_mem(t7);
    t11 = xsi_string_variable_get_image(t16, t4, t5);
    t24 = ((STD_STANDARD) + 1008);
    t31 = (t35 + 0U);
    t32 = (t31 + 0U);
    *((int *)t32) = 1;
    t32 = (t31 + 4U);
    *((int *)t32) = 25;
    t32 = (t31 + 8U);
    *((int *)t32) = 1;
    t9 = (25 - 1);
    t13 = (t9 * 1);
    t13 = (t13 + 1);
    t32 = (t31 + 12U);
    *((unsigned int *)t32) = t13;
    t12 = xsi_base_array_concat(t12, t23, t24, (char)97, t2, t35, (char)97, t11, t16, (char)101);
    t32 = (t0 + 9244);
    t38 = ((STD_STANDARD) + 1008);
    t40 = (t39 + 0U);
    t41 = (t40 + 0U);
    *((int *)t41) = 1;
    t41 = (t40 + 4U);
    *((int *)t41) = 19;
    t41 = (t40 + 8U);
    *((int *)t41) = 1;
    t17 = (19 - 1);
    t13 = (t17 * 1);
    t13 = (t13 + 1);
    t41 = (t40 + 12U);
    *((unsigned int *)t41) = t13;
    t36 = xsi_base_array_concat(t36, t37, t38, (char)97, t12, t23, (char)97, t32, t39, (char)101);
    t41 = (t0 + 9263);
    t45 = ((STD_STANDARD) + 1008);
    t46 = (t0 + 8356U);
    t43 = xsi_base_array_concat(t43, t44, t45, (char)97, t36, t37, (char)97, t41, t46, (char)101);
    t47 = (t0 + 9281);
    t51 = ((STD_STANDARD) + 1008);
    t53 = (t52 + 0U);
    t54 = (t53 + 0U);
    *((int *)t54) = 1;
    t54 = (t53 + 4U);
    *((int *)t54) = 14;
    t54 = (t53 + 8U);
    *((int *)t54) = 1;
    t19 = (14 - 1);
    t13 = (t19 * 1);
    t13 = (t13 + 1);
    t54 = (t53 + 12U);
    *((unsigned int *)t54) = t13;
    t49 = xsi_base_array_concat(t49, t50, t51, (char)97, t43, t44, (char)97, t47, t52, (char)101);
    t13 = (25U + 5U);
    t14 = (t13 + 19U);
    t15 = (t14 + 18U);
    t18 = (t15 + 14U);
    xsi_report(t49, t18, (unsigned char)0);
    xsi_set_current_line(182, ng4);
    if ((unsigned char)0 == 0)
        goto LAB15;

LAB16:    xsi_set_current_line(183, ng4);

LAB19:    *((char **)t1) = &&LAB20;

LAB1:    return;
LAB4:    xsi_set_current_line(149, ng4);
    t4 = (t0 + 9022);
    xsi_report(t4, 49U, (unsigned char)2);
    xsi_set_current_line(150, ng4);
    t2 = (t0 + 2648U);
    t3 = *((char **)t2);
    t7 = *((int *)t3);
    t9 = (t7 + 1);
    t2 = (t0 + 2648U);
    t4 = *((char **)t2);
    t2 = (t4 + 0);
    *((int *)t2) = t9;
    goto LAB5;

LAB8:    xsi_set_current_line(157, ng4);
    t5 = (t0 + 3216U);
    t8 = std_textio_endfile(t5);
    if (t8 != 0)
        goto LAB10;

LAB11:    xsi_set_current_line(158, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 3216U);
    t4 = (t0 + 3392U);
    std_textio_readline(STD_TEXTIO, t2, t3, t4);
    xsi_set_current_line(159, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 3392U);
    t4 = (t0 + 3752U);
    t5 = (t4 + 56U);
    t6 = *((char **)t5);
    t5 = (t0 + 8420U);
    std_textio_read14(STD_TEXTIO, t2, t3, t6, t5);
    xsi_set_current_line(160, ng4);
    t2 = (t0 + 3752U);
    t3 = (t2 + 56U);
    t4 = *((char **)t3);
    t3 = (t0 + 8420U);
    t7 = work_a_0923637118_3553469787_sub_3494266760_3396091961(t0, t4, t3);
    t5 = (t0 + 2408U);
    t6 = *((char **)t5);
    t5 = (t6 + 0);
    *((int *)t5) = t7;
    xsi_set_current_line(161, ng4);
    t2 = (t0 + 4392);
    t3 = (t0 + 9089);
    t4 = (t0 + 2408U);
    t5 = *((char **)t4);
    t7 = *((int *)t5);
    t4 = (t0 + 9097);
    t11 = (t16 + 0U);
    t12 = (t11 + 0U);
    *((int *)t12) = 1;
    t12 = (t11 + 4U);
    *((int *)t12) = 17;
    t12 = (t11 + 8U);
    *((int *)t12) = 1;
    t9 = (17 - 1);
    t13 = (t9 * 1);
    t13 = (t13 + 1);
    t12 = (t11 + 12U);
    *((unsigned int *)t12) = t13;
    work_a_0923637118_3553469787_sub_2352827366_826851393(t0, t2, *((int *)t3), t7, t4, t16);

LAB9:    t2 = (t0 + 9089);
    t17 = *((int *)t2);
    t3 = (t0 + 9093);
    t19 = *((int *)t3);
    if (t17 == t19)
        goto LAB10;

LAB12:    t7 = (t17 + 1);
    t17 = t7;
    t4 = (t0 + 9089);
    *((int *)t4) = t17;
    goto LAB7;

LAB13:    t2 = (t0 + 9187);
    t5 = ((STD_STANDARD) + 384);
    t6 = (t0 + 2648U);
    t11 = *((char **)t6);
    t9 = *((int *)t11);
    t6 = xsi_int_to_mem(t9);
    t12 = xsi_string_variable_get_image(t16, t5, t6);
    t31 = ((STD_STANDARD) + 1008);
    t32 = (t35 + 0U);
    t33 = (t32 + 0U);
    *((int *)t33) = 1;
    t33 = (t32 + 4U);
    *((int *)t33) = 32;
    t33 = (t32 + 8U);
    *((int *)t33) = 1;
    t17 = (32 - 1);
    t13 = (t17 * 1);
    t13 = (t13 + 1);
    t33 = (t32 + 12U);
    *((unsigned int *)t33) = t13;
    t24 = xsi_base_array_concat(t24, t23, t31, (char)97, t2, t35, (char)97, t12, t16, (char)101);
    t33 = (t16 + 12U);
    t13 = *((unsigned int *)t33);
    t14 = (32U + t13);
    xsi_report(t24, t14, (unsigned char)3);
    goto LAB14;

LAB15:    t2 = (t0 + 9295);
    xsi_report(t2, 6U, (unsigned char)3);
    goto LAB16;

LAB17:    goto LAB2;

LAB18:    goto LAB17;

LAB20:    goto LAB18;

}


extern void work_a_0923637118_3553469787_init()
{
	static char *pe[] = {(void *)work_a_0923637118_3553469787_p_0,(void *)work_a_0923637118_3553469787_p_1};
	static char *se[] = {(void *)work_a_0923637118_3553469787_sub_1258083459_3396091961,(void *)work_a_0923637118_3553469787_sub_3494266760_3396091961,(void *)work_a_0923637118_3553469787_sub_424647233_3828004442,(void *)work_a_0923637118_3553469787_sub_2033424711_826851393,(void *)work_a_0923637118_3553469787_sub_2352827366_826851393};
	xsi_register_didat("work_a_0923637118_3553469787", "isim/tb_template_rom_isim_beh.exe.sim/work/a_0923637118_3553469787.didat");
	xsi_register_executes(pe);
	xsi_register_subprogram_executes(se);
}
