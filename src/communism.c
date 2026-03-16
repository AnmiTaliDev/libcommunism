/*
 * libcommunism — satirical wealth redistribution algorithm
 * Copyright (C) AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: Unlicense
 */

#include "communism.h"

const char *communism_strerror(int rc)
{
    switch (rc) {
    case COMMUNISM_OK:
        return "Long live the Party!";
    case COMMUNISM_ERR_ARGS:
        return "Error: invalid arguments.";
    case COMMUNISM_ERR_BURZH:
        return "PETTY-BOURGEOIS DEVIATION: you attempted to give the leader less "
               "than a rank-and-file Party member. You are under arrest.";
    default:
        return "Unknown counter-revolutionary error.";
    }
}

int64_t communism_sum(const int64_t *arr, size_t n)
{
    int64_t s = 0;
    for (size_t i = 0; i < n; i++)
        s += arr[i];
    return s;
}

double communism_sum_f(const double *arr, size_t n)
{
    double s = 0.0;
    for (size_t i = 0; i < n; i++)
        s += arr[i];
    return s;
}

int communism_apply(int64_t *arr, size_t n, size_t k)
{
    if (!arr || n == 0 || k == 0 || k > n)
        return COMMUNISM_ERR_ARGS;

    int64_t s = communism_sum(arr, n);
    int64_t leader = s - (int64_t)(k - 1);

    /* Petty-bourgeois deviation: the leader would receive less than an apparatchik's ration */
    if (leader < 1)
        return COMMUNISM_ERR_BURZH;

    arr[0] = leader;

    for (size_t i = 1; i < k; i++)
        arr[i] = 1;

    for (size_t i = k; i < n; i++)
        arr[i] = 0;

    return COMMUNISM_OK;
}

int communism_apply_f(double *arr, size_t n, size_t k)
{
    if (!arr || n == 0 || k == 0 || k > n)
        return COMMUNISM_ERR_ARGS;

    double s = communism_sum_f(arr, n);
    double leader = s - (double)(k - 1);

    if (leader < 1.0)
        return COMMUNISM_ERR_BURZH;

    arr[0] = leader;

    for (size_t i = 1; i < k; i++)
        arr[i] = 1.0;

    for (size_t i = k; i < n; i++)
        arr[i] = 0.0;

    return COMMUNISM_OK;
}
