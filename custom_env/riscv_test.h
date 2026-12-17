#ifndef _NORALITE_RISCV_TEST_H
#define _NORALITE_RISCV_TEST_H

#define RVTEST_RV32U

#define RVTEST_CODE_BEGIN \
    .text;                \
    .globl _start;        \
    _start:

#define TESTNUM x3

#define RVTEST_PASS      \
    lui x10, 0x10000;    \
    addi TESTNUM, x0, 1; \
    sw TESTNUM, 4(x10);  \
    sw TESTNUM, 8(x10);

#define RVTEST_FAIL     \
    lui x10, 0x10000;   \
    sw TESTNUM, 4(x10); \
    sw TESTNUM, 8(x10);

#define RVTEST_CODE_END

#define RVTEST_DATA_BEGIN \
    .data;                \
    .align 2;

#define RVTEST_DATA_END

#endif