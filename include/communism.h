/*
 * libcommunism — satirical wealth redistribution algorithm
 * Copyright (C) AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: Unlicense
 *
 * Under communism, the Party takes everything. A handful of apparatchiks
 * get a minimum ration. Everyone else gets nothing.
 *
 *   a'[0]        = S - (k - 1)   // The Party
 *   a'[1..k-1]   = 1             // The Privileged
 *   a'[k..n-1]   = 0             // The Corpses
 *
 * where S = sum of all elements, k = size of the ruling class.
 */

#ifndef COMMUNISM_H
#define COMMUNISM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return codes */
#define COMMUNISM_OK            0   /* Success */
#define COMMUNISM_ERR_ARGS     -1   /* Invalid arguments */
#define COMMUNISM_ERR_BURZH    -2   /* Petty-bourgeois deviation: the leader would get less than the people */

/*
 * communism_strerror — human-readable accusation for a return code.
 */
const char *communism_strerror(int rc);

/*
 * communism_apply — redistribute an int64_t array according to Party doctrine.
 *
 * arr  : array to redistribute in-place
 * n    : number of elements
 * k    : ruling-class size (1 Party secretary + k-1 apparatchiks); must satisfy 1 <= k <= n
 *
 * Returns COMMUNISM_OK on success.
 *         COMMUNISM_ERR_ARGS    if arguments are invalid.
 *         COMMUNISM_ERR_BURZH   if the resulting leader's share < 1 (petty-bourgeois deviation).
 *         Array is NOT modified on error.
 */
int communism_apply(int64_t *arr, size_t n, size_t k);

/*
 * communism_apply_f — same doctrine for double arrays.
 */
int communism_apply_f(double *arr, size_t n, size_t k);

/*
 * communism_sum — compute the sum of an int64_t array (convenience helper).
 */
int64_t communism_sum(const int64_t *arr, size_t n);

/*
 * communism_sum_f — compute the sum of a double array.
 */
double communism_sum_f(const double *arr, size_t n);

#ifdef __cplusplus
}
#endif

#endif /* COMMUNISM_H */
