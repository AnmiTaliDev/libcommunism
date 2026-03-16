/*
 * libcommunism — tests
 * Copyright (C) AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: Unlicense
 */

#include <stdio.h>
#include <assert.h>
#include "communism.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s\n", msg); \
        failures++; \
    } else { \
        printf("OK:   %s\n", msg); \
    } \
} while (0)

static void test_example_from_spec(void)
{
    /* Array: 3, 5, 1, 2, 9, 7, 5, 4  — S=36, k=4 */
    int64_t arr[] = {3, 5, 1, 2, 9, 7, 5, 4};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    int rc = communism_apply(arr, n, 4);
    CHECK(rc == 0,               "apply returns 0");
    CHECK(arr[0] == 33,          "party secretary gets 33");
    CHECK(arr[1] == 1,           "apparatchik 1 gets 1");
    CHECK(arr[2] == 1,           "apparatchik 2 gets 1");
    CHECK(arr[3] == 1,           "apparatchik 3 gets 1");
    CHECK(arr[4] == 0,           "citizen 4 gets 0");
    CHECK(arr[5] == 0,           "citizen 5 gets 0");
    CHECK(arr[6] == 0,           "citizen 6 gets 0");
    CHECK(arr[7] == 0,           "citizen 7 gets 0");

    /* Sum must be conserved */
    CHECK(communism_sum(arr, n) == 36, "sum is conserved");
}

static void test_k_equals_n(void)
{
    /* All citizens are "privileged", Party still takes the lion's share */
    int64_t arr[] = {10, 10, 10};
    communism_apply(arr, 3, 3);
    CHECK(arr[0] == 28, "party gets 28 when k==n");
    CHECK(arr[1] == 1,  "apparatchik 1 gets 1");
    CHECK(arr[2] == 1,  "apparatchik 2 gets 1");
}

static void test_k_equals_1(void)
{
    /* Pure totalitarianism: only the Party, no rations for anyone */
    int64_t arr[] = {4, 6, 10};
    communism_apply(arr, 3, 1);
    CHECK(arr[0] == 20, "party takes everything when k==1");
    CHECK(arr[1] == 0,  "citizen 1 gets nothing");
    CHECK(arr[2] == 0,  "citizen 2 gets nothing");
}

static void test_invalid_args(void)
{
    int64_t arr[] = {1, 2, 3};
    CHECK(communism_apply(NULL, 3, 1) == COMMUNISM_ERR_ARGS, "null array returns ERR_ARGS");
    CHECK(communism_apply(arr, 0, 1)  == COMMUNISM_ERR_ARGS, "n=0 returns ERR_ARGS");
    CHECK(communism_apply(arr, 3, 0)  == COMMUNISM_ERR_ARGS, "k=0 returns ERR_ARGS");
    CHECK(communism_apply(arr, 3, 4)  == COMMUNISM_ERR_ARGS, "k>n returns ERR_ARGS");
}

static void test_burzh(void)
{
    /* S=3, k=4 => leader would get 3-(4-1)=0 < 1 => petty-bourgeois deviation */
    int64_t arr[] = {1, 1, 1, 0};
    int64_t orig0 = arr[0];
    int rc = communism_apply(arr, 4, 4);
    CHECK(rc == COMMUNISM_ERR_BURZH, "burzh: returns ERR_BURZH when leader < 1");
    CHECK(arr[0] == orig0,           "burzh: array not modified on error");
    printf("      Accusation: %s\n", communism_strerror(rc));

    /* S=-5, k=1 => leader would get -5 < 1 */
    int64_t arr2[] = {-5, 0, 0};
    rc = communism_apply(arr2, 3, 1);
    CHECK(rc == COMMUNISM_ERR_BURZH, "burzh: negative sum also triggers ERR_BURZH");

    /* float variant */
    double farr[] = {0.5, 0.5};
    rc = communism_apply_f(farr, 2, 2);
    CHECK(rc == COMMUNISM_ERR_BURZH, "burzh float: returns ERR_BURZH");

    /* Boundary: exactly 1 — not a deviation */
    int64_t arr3[] = {1};
    rc = communism_apply(arr3, 1, 1);
    CHECK(rc == COMMUNISM_OK,  "burzh: leader==1 is acceptable");
    CHECK(arr3[0] == 1,        "burzh: leader==1 value correct");
}

static void test_float(void)
{
    double arr[] = {3.0, 5.0, 1.0, 2.0, 9.0, 7.0, 5.0, 4.0};
    size_t n = sizeof(arr) / sizeof(arr[0]);
    communism_apply_f(arr, n, 4);
    CHECK(arr[0] == 33.0, "float: party gets 33.0");
    CHECK(arr[1] == 1.0,  "float: apparatchik gets 1.0");
    CHECK(arr[4] == 0.0,  "float: citizen gets 0.0");
}

int main(void)
{
    printf("=== libcommunism test suite ===\n");
    test_example_from_spec();
    test_k_equals_n();
    test_k_equals_1();
    test_invalid_args();
    test_burzh();
    test_float();

    if (failures == 0) {
        printf("\nAll tests passed. The Party is pleased.\n");
        return 0;
    } else {
        fprintf(stderr, "\n%d test(s) failed. You have been denounced.\n", failures);
        return 1;
    }
}
