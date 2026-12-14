#pragma once

#include <ap_fixed.h>
#include <hls_math.h>
#include <hls_vector.h>
#include <iostream>
#include <fstream>
#include <cmath>
#include <stdio.h>
#include "hls_stream.h"
#include "ap_int.h"
#include <math.h>

#define N 32

typedef float fp;

void inv
(
		fp in_re[N][N],
		fp in_im[N][N],
		fp out_re[N][N],
		fp out_im[N][N]
);




