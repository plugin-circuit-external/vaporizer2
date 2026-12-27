/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

// #include "VASTEngineHeader.h" // circular!
#include "../VASTPluginConstants.h"
#include "../VASTEngineHeader.h"
#include "time.h"
#include <cmath>
#include <cstring>
#include <string>
#include <stdio.h>
#ifdef __aarch64__ //arm64
    #include "../../sse2neon.h"
#else
    #include "immintrin.h"
#endif

#define ARC4RANDOMMAX 4294967295 // (2^32 - 1)

JUCE_BEGIN_IGNORE_WARNINGS_GCC_LIKE("-Wconversion")
JUCE_BEGIN_IGNORE_WARNINGS_MSVC(4244 4267) //C4244 conversion from 'type1' to 'type2', possible loss of data //C4267 conversion from 'size_t' to 'type', possible loss of data

enum fu_type
{
	fut_none = 0,
	fut_vastiir6,
	fut_vastsvf,
	fut_vastldf,
	fut_vastkrg12,
	fut_vastcomb,
	fut_vastscream,
	fut_lp12,
	fut_lp24,
	fut_lpmoog,
	fut_hp12,
	fut_hp24,
	fut_bp12,
	fut_br12,
	fut_comb,
	fut_SNH,
	// fut_comb_neg,
	// fut_apf,
	n_fu_type,
};

enum fu_subtype
{
	st_SVF = 0,
	st_vastsvf_lp,
	st_vastsvf_hp,
	st_vastsvf_bp,
	st_vastldf_LPF12,
	st_vastldf_HPF12,
	st_vastldf_LPF24,
	st_vastldf_HPF24,
	st_vastkrg12,
	st_vastkrg12sat,
	st_moog6,
	st_moog12,
	st_moog18,
	st_moog24,
	st_Rough,
	st_Smooth,
	st_Medium, // disabled
	st_iir_bp,
	st_iir_lp,
	st_iir_ap,
	st_iir_hp,
	st_iir_hs,
	st_iir_ls,
	st_iir_no,
	st_iir_pk
};

enum ws_type
{
	wst_none = 0,
	wst_tanh,
	wst_hard,
	wst_asym,
	wst_sinus,
	wst_digi,
	n_ws_type,
};

enum fb_configuration
{
	fb_serial = 0,
	fb_serial2,
	fb_serial3,
	fb_dual,
	fb_dual2,
	fb_stereo,
	fb_ring,
	fb_wide,
	n_fb_configuration,
};

const float c_driftfilter = 0.00001f;
const float c_driftm = 1.f / sqrt(c_driftfilter);
const float c_randdriftfilter_slow = 0.000001f;									 
const float c_randdriftm_slow = 1.f / sqrt(c_randdriftfilter_slow);
const float c_randdriftfilter_fast = 0.001f;
const float c_randdriftm_fast = 1.f / sqrt(c_randdriftfilter_fast);

const int n_cm_coeffs = 8; 
const int n_filter_registers = 5;
const int BLOCK_SIZE = 32;
const int MAX_FILTER_OVERSAMPLING = 4;
const int BLOCK_SIZE_OS = MAX_FILTER_OVERSAMPLING * BLOCK_SIZE;
const float BLOCK_SIZE_OS_INV = 1.f / BLOCK_SIZE_OS;
const int BLOCK_SIZE_QUAD = BLOCK_SIZE >> 2;
const int FIRipol_M = 256;
const int FIRipol_M_bits = 8;
const int FIRipol_N = 12;
const int FIRoffset = FIRipol_N >> 1;
const int FIRipolI16_N = 8;
const int FIRoffsetI16 = FIRipolI16_N >> 1;
const int MAX_FB_COMB = 2048; // must be 2^n
//const int MAX_FB_COMB = 65536; // must be 2^n

// From Surge (GPL-3.0, https://github.com/surge-synthesizer/surge)
inline float i2f_binary_cast(unsigned int i)
{
	float f;
	std::memcpy(&f, &i, sizeof(f));
	return f;
}

const __m128 m128_mask_signbit = _mm_set1_ps(i2f_binary_cast(0x80000000));
const __m128 m128_mask_absval = _mm_set1_ps(i2f_binary_cast(0x7fffffff));
const __m128 m128_one = _mm_set1_ps(1.0f);
//for ladder filter
const __m128 m128_minus1 = _mm_set1_ps(-1.f);
const __m128 m128_minus4 = _mm_set1_ps(-4.f);
const __m128 m128_ldfc1 = _mm_set1_ps(0.76923076923f);
const __m128 m128_ldfc2 = _mm_set1_ps(0.23076923076f);

inline float limit_range(float x, float low, float high)
{
	float result;
	_mm_store_ss(&result,
		_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&low)), _mm_load_ss(&high)));
	return result;
}

inline __m128 sum_ps_to_ss(__m128 x)
{
	/*__m128 a = _mm_add_ss(x,_mm_shuffle_ps(x,x,_MM_SHUFFLE(0,0,0,1)));
	__m128 b =
	_mm_add_ss(_mm_shuffle_ps(x,x,_MM_SHUFFLE(0,0,0,2)),_mm_shuffle_ps(x,x,_MM_SHUFFLE(0,0,0,3)));
	return _mm_add_ss(a,b);*/
	__m128 a = _mm_add_ps(x, _mm_movehl_ps(x, x));
	return _mm_add_ss(a, _mm_shuffle_ps(a, a, _MM_SHUFFLE(0, 0, 0, 1)));
}

inline void snap_to_zero_ps(__m128 &x)
{
	const __m128 x_min = _mm_set1_ps(-1.0e-8f);
	const __m128 x_max = _mm_set1_ps(1.0e-8f);
	__m128 mask1 = _mm_cmpge_ps(x, x_max); // ? 0xffffffff : 0
	__m128 mask2 = _mm_cmple_ps(x, x_min); // ? 0xffffffff : 0
	mask1 = _mm_or_ps(mask1, mask2); // 0xffffffff where x > xmax || x < xmin
	x = _mm_and_ps(mask1, x);
}

inline __m128 softclip_ps(__m128 in)
{
	// y = x - (4/27)*x^3,  x € [-1.5 .. 1.5]
	const __m128 a = _mm_set1_ps(-4.f / 27.f);

	const __m128 x_min = _mm_set1_ps(-1.5f);
	const __m128 x_max = _mm_set1_ps(1.5f);

	__m128 x = _mm_max_ps(_mm_min_ps(in, x_max), x_min);
	__m128 xx = _mm_mul_ps(x, x);
	__m128 t = _mm_mul_ps(x, a);
	t = _mm_mul_ps(t, xx);
	t = _mm_add_ps(t, x);

	return t;
}

inline __m128 softclip8_ps(__m128 in)
{
	const __m128 a = _mm_set1_ps(-0.00028935185185f);

	const __m128 x_min = _mm_set1_ps(-12.f);
	const __m128 x_max = _mm_set1_ps(12.f);

	__m128 x = _mm_max_ps(_mm_min_ps(in, x_max), x_min);
	__m128 xx = _mm_mul_ps(x, x);
	__m128 t = _mm_mul_ps(x, a);
	t = _mm_mul_ps(t, xx);
	t = _mm_add_ps(t, x);
	return t;
}

inline double sincf(double x)
{
	if (x == 0)
		return 1;
	return (sin(M_PI * x)) / (M_PI * x);
}

inline double symmetric_blackman(double i, int n)
{
	// if (i>=n) return 0;
	i -= (n / 2);
	return (0.42 - 0.5 * cos(2 * M_PI * i / (n)) + 0.08 * cos(4 * M_PI * i / (n)));
}

#define vMul _mm_mul_ps
#define vMAdd(a, b, c) _mm_add_ps(_mm_mul_ps(a, b), c)
#define vFloat __m128

inline void set1f(__m128& m, int i, float f)
{
	*((float*)&m + i) = f;
}

inline float get1f(__m128 m, int i)
{
	return *((float*)&m + i);
}

// This port's end of Surge's part

inline double cubicBezierApproximation(double x, double curvy) { //x and curvy 0..1
	//control points 2 and 3 are the same and p2x = 1- p2y
	//https://math.stackexchange.com/questions/26846/is-there-an-explicit-form-for-cubic-b%C3%A9zier-curves	
	// scale axis
	jassert((curvy >= 0.f) && (curvy <= 1.f));
	jassert((x >= 0.f) && (x <= 1.f));
	if (x < 0.f) x = 0.f;
	if (x > 1.f) x = 1.f;
	if (approximatelyEqual(curvy, 0.5))	
		return x; //perfopt
	else if (curvy <= 0.000001)
		return 0.0 ; //CHECK
	else if (curvy >= 0.999999)
		//return (x > 0.001f) ? 1.0 : 0.0; //CHECK
		return 1.0; //CHECK
	else {
		double xscale1 = 2.0 * x  * (1.0 - x) * curvy + x * x;
		double xscale2 = 2.0 * xscale1  * (1.0 - xscale1) * curvy + xscale1 * xscale1;
		double xscale3 = 2.0 * xscale2  * (1.0 - xscale2) * curvy + xscale2 * xscale2;
		double xscale4 = 2.0 * xscale3  * (1.0 - xscale3) * curvy + xscale3 * xscale3;
		xscale4 = 2.0 * xscale4  * (1.0 - xscale4) * curvy + xscale4 * xscale4;
		jassert((xscale4 >= 0.f) && (xscale4 <= 1.f));
		return xscale4;
	}
	return x; //default
}

// base ^ exponent. Exact for whole exponents but for a factor of 0.971; between them it follows a straight line in the upper half of
// the double, which holds the exponent (Schraudolph's method). The tuning of the unison voices relies on just this error.
inline double fastPrecisePow(double base, double exponent) {
	if (base < 0.0 || exponent < 0.0)
		return powf(base, exponent);

	constexpr int one = 0x3FEF127F;
	int whole = int(exponent);
	juce::int64 bits;
	std::memcpy(&bits, &base, sizeof(bits));
	bits = juce::int64((exponent - whole) * (int(bits >> 32) - one) + one) << 32;
	double fraction;
	std::memcpy(&fraction, &bits, sizeof(fraction));

	double result = 1.0;
	for (; whole > 0; whole /= 2, base *= base)
		if (whole % 2 == 1)
			result *= base;
	return result * fraction;
}

// The straight line through (x1, y1) and (x2, y2)
inline float dLinTerp(float x1, float x2, float y1, float y2, float x) {
	return x1 == x2 ? y1 : juce::jmap(x, x1, x2, y1, y2);
}

JUCE_END_IGNORE_WARNINGS_MSVC
JUCE_END_IGNORE_WARNINGS_GCC_LIKE
