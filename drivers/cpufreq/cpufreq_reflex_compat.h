/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Reflex CPUFreq governor: Linux 6.1 compatibility header.
 *
 * - Energy Model power is already in microwatts on 6.1 (converted in 5.19),
 *   and pd->table is a fixed struct em_perf_state array (RCU em_perf_table
 *   landed in 6.9).
 * - cpufreq_driver_adjust_perf() takes (cpu, min_perf, target_perf, capacity).
 */
#ifndef _CPUFREQ_REFLEX_COMPAT_H
#define _CPUFREQ_REFLEX_COMPAT_H

#ifdef CONFIG_ENERGY_MODEL
#define em_perf_table	em_perf_state
#define em_table	table

static inline struct em_perf_state *
em_perf_state_from_pd(struct em_perf_domain *pd)
{
	return pd->table;
}
#endif /* CONFIG_ENERGY_MODEL */

static inline void rfx_adjust_perf(struct cpufreq_policy *policy,
				   unsigned long min_perf,
				   unsigned long target_perf,
				   unsigned long max_perf,
				   unsigned long capacity)
{
	cpufreq_driver_adjust_perf(policy->cpu, min_perf, target_perf,
				   capacity);
}

#endif /* _CPUFREQ_REFLEX_COMPAT_H */
