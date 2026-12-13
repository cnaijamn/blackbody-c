/*-
 * BSD 3-Clause License
 *
 * Copyright (c) 2018 Chez Naijamn
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include <math.h>

#include "blackbody.h"

/*
 * Color matching function table.
 */
static const double _cmf_lambda_d = 5.0e-9;
static struct _cmf_t {
	double lambda; /* wave length[ms] */
	double cmf[3]; /* color matching function (2-deg) */
} _cmf_table[] = {
#define CMF_ENTRY(lambda, cmf1, cmf2, cmf3) { lambda, { cmf1, cmf2, cmf3 } },
#include "ciexyz31.h"
#undef CMF_ENTRY
};

#define GAMMA_TABLE_SIZE 5000
static double __gamma_table[GAMMA_TABLE_SIZE + 1];

static void	 __init_gamma_table(void);
static double	 __correct_gamma(double);
static double	 __planck_law(double, double);

__attribute__((constructor))
static void __start_module(void)
{
	__init_gamma_table();
}

/*
 * Black body color xyz. Function of temperature T[K]
 */
void
blackbody_xyz(double T, double xyz[3])
{
	static int n = sizeof(_cmf_table) / sizeof(struct _cmf_t);

	xyz[0] = xyz[1] = xyz[2] = 0.0;
	for (int i = 0; i < n; i++) {
		double spd = __planck_law(_cmf_table[i].lambda, T);
		xyz[0] += spd * _cmf_lambda_d * _cmf_table[i].cmf[0];
		xyz[1] += spd * _cmf_lambda_d * _cmf_table[i].cmf[1];
		xyz[2] += spd * _cmf_lambda_d * _cmf_table[i].cmf[2];
	}

	double max = (xyz[0] > xyz[1])
	    ? ((xyz[0] > xyz[2]) ? xyz[0] : xyz[2])
	    : ((xyz[1] > xyz[2]) ? xyz[1] : xyz[2]);

	xyz[0] /= max;
	xyz[1] /= max;
	xyz[2] /= max;
}

/*
 * Black body color rgb. Function of temperature T[K]
 */
void
blackbody_rgb(double T, double rgb[3])
{
	double xyz[3];

	blackbody_xyz(T, xyz);
	rgb[0] =  3.2410 * xyz[0] + -1.5374 * xyz[1] + -0.4986 * xyz[2];
	rgb[1] = -0.9692 * xyz[0] +  1.8760 * xyz[1] +  0.0416 * xyz[2];
	rgb[2] =  0.0556 * xyz[0] + -0.2040 * xyz[1] +  1.0570 * xyz[2];

	rgb[0] = __correct_gamma(rgb[0]);
	rgb[1] = __correct_gamma(rgb[1]);
	rgb[2] = __correct_gamma(rgb[2]);
}

void
blackbody_rgb256(double T, uint8_t rgb[3])
{
	double tmp[3];

	blackbody_rgb(T, tmp);
	rgb[0] = (uint8_t)(tmp[0] * 255.0);
	rgb[1] = (uint8_t)(tmp[1] * 255.0);
	rgb[2] = (uint8_t)(tmp[2] * 255.0);
}

static void
__init_gamma_table(void)
{
	int i;
	double lv;

	for (i = 0; i <= GAMMA_TABLE_SIZE; i++) {
		lv = (double)i / (double)GAMMA_TABLE_SIZE;

		if (lv <= 0.0031308)
			lv = 12.92 * lv;
		else
			lv = 1.055 * pow(lv, 1.0 / 2.4) - 0.055;

		__gamma_table[i] = lv;
	}
}

static double
__correct_gamma(double v)
{
	int i = (int)(v * GAMMA_TABLE_SIZE);

	i = i > GAMMA_TABLE_SIZE
	    ? GAMMA_TABLE_SIZE
	    : (i < 0 ? 0 : i);

	return __gamma_table[i];
}

static double
__planck_law(double lambda /* wavelength[m/s] */, double T /* temperature[K] */)
{
	/* h: Planck's constant.    6.62606885e-27(erg s) */
	/* c: the speed of light.   2.99792458e8(m/s) */
	/* k: Boltzmann's constant. 1.3806504e-16(erg/K) */
	static const double hc_div_k = 1.438775136e-2f; /* hc/k */
	static const double _2_hc_2 = 1.191042739e-9f; /* 2hc^2 */
	double lambda5 = lambda * lambda;

	lambda5 = lambda5 * lambda5 * lambda;
	return _2_hc_2 / lambda5 / (exp(hc_div_k / (lambda * T)) - 1.0);
}
