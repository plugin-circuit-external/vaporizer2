/*
VAST Dynamics Audio Software (TM)
*/

#pragma once
#include "../VASTEngineHeader.h"
#ifdef __aarch64__ //arm64
	#include "../../sse2neon.h"
#else
	#include "emmintrin.h"
#endif

#define C_FACTOR4_IR_LENGTH 512
#define C_FACTOR4_OVERSAMPLE 4

const unsigned int halfrate_max_M = 6;

class alignas(16) CDecimator //alignas(16) is important
{
public:
	CDecimator();

	void init(const float* impulseResponse); // C_FACTOR4_IR_LENGTH values
	void reset();

	// By two, with allpasses side by side: the HalfRateFilter of Surge (GPL-3.0, https://github.com/surge-synthesizer/surge)
	void decimateSamples2(float* pLeftDeciBuffer, float* pRightDeciBuffer, 
		int numSamples = 64,
		float* outL = 0,
		float* outR = 0); // process in-place. the new block will be half the size
	// By four, with the impulse response: takes four samples of each channel, gives one
	void decimateSamples4(const float* left, const float* right, float& outLeft, float& outRight);

private:
	alignas(16) float m_response[C_FACTOR4_IR_LENGTH] = {};
	// The newest sample comes first. Everything is there twice, so that a line can always be read in one go
	alignas(16) float m_lineLeft[2 * C_FACTOR4_IR_LENGTH] = {};
	alignas(16) float m_lineRight[2 * C_FACTOR4_IR_LENGTH] = {};
	int m_newest = 0;

	//for halfband
	void factor2DecimatorLoadCoefficients();
	void factor2DecimatorSetCoefficients(float* cA, float* cB);
	void factor2DecimatorReset();
	
	int M;
	bool steep;
	float oldoutL, oldoutR;
	__m128 va[halfrate_max_M];
	__m128 vx0[halfrate_max_M];
	__m128 vx1[halfrate_max_M];
	__m128 vx2[halfrate_max_M];
	__m128 vy0[halfrate_max_M];
	__m128 vy1[halfrate_max_M];
	__m128 vy2[halfrate_max_M];
	__m128 oldout;
};

