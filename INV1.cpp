#include "INV.h"
//============================================================//
struct Complex
{
    fp re;
    fp im;
};
//============================================================//
static Complex complex_mul(Complex a, Complex b)
{
#pragma HLS INLINE
    fp ac = a.re * b.re;
    fp bd = a.im * b.im;
    fp ad = a.re * b.im;
    fp bc = a.im * b.re;
    Complex result;
    result.re = ac - bd;
    result.im = ad + bc;
    return result;
}
//============================================================//
static Complex complex_reciprocal(Complex x)
{
#pragma HLS INLINE
    fp den = x.re * x.re + x.im * x.im;
    fp inv_den = (fp)1.0 / den;
    Complex result;
    result.re = x.re * inv_den;
    result.im = -x.im * inv_den;
    return result;
}
//============================================================//
void inv
(
    fp in_re[N][N],
    fp in_im[N][N],
    fp out_re[N][N],
    fp out_im[N][N]
)
{
#pragma HLS INTERFACE ap_ctrl_hs port=return
#pragma HLS INTERFACE ap_memory port=in_re
#pragma HLS INTERFACE ap_memory port=in_im
#pragma HLS INTERFACE ap_memory port=out_re
#pragma HLS INTERFACE ap_memory port=out_im

    static Complex AUG[N][2*N];
#pragma HLS AGGREGATE variable=AUG compact=bit
#pragma HLS ARRAY_PARTITION variable=AUG cyclic dim=2 factor=4
#pragma HLS BIND_STORAGE variable=AUG type=ram_s2p impl=bram latency=1
    static Complex pivot_row[2*N];
#pragma HLS ARRAY_PARTITION variable=pivot_row complete dim=1
    //========================================================//
    // LOAD INPUT MATRIX
    //========================================================//
    LOAD_I:
    for(int i=0;i<N;i++)
    {
        LOAD_J:
        for(int j=0;j<N;j++)
        {
#pragma HLS PIPELINE II=1
            Complex value;
            value.re = in_re[i][j];
            value.im = in_im[i][j];
            AUG[i][j] = value;
        }
    }
    //========================================================//
    // INITIALIZE IDENTITY MATRIX
    //========================================================//
    IDENTITY_I:
    for(int i=0;i<N;i++)
    {
        IDENTITY_J:
        for(int j=0;j<N;j++)
        {
#pragma HLS PIPELINE II=1
            Complex value;
            value.re = (i==j) ? (fp)1.0 : (fp)0.0;
            value.im = (fp)0.0;
            AUG[i][N+j] = value;
        }
    }
    //========================================================//
    // GAUSS-JORDAN ELIMINATION
    //========================================================//
    PIVOT_LOOP:
    for(int i=0;i<N;i++)
    {
        //====================================================//
        // PIVOT RECIPROCAL
        //====================================================//
        Complex pivot = AUG[i][i];
        Complex pivot_inv = complex_reciprocal(pivot);
        //====================================================//
        // NORMALIZE PIVOT ROW
        //====================================================//
        NORMALIZE_LOOP:
        for(int k=0;k<2*N;k++)
        {
#pragma HLS PIPELINE II=1
#pragma HLS DEPENDENCE variable=AUG inter false
            Complex current = AUG[i][k];
            Complex normalized = complex_mul(pivot_inv,current);
            AUG[i][k] = normalized;
            pivot_row[k] = normalized;
        }
        //====================================================//
        // ELIMINATE OTHER ROWS
        //====================================================//
        ROW_LOOP:
        for(int j=0;j<N;j++)
        {
            if(j!=i)
            {
                Complex factor = AUG[j][i];
                //============================================//
                // ELIMINATION PIPELINE
                //============================================//
                ELIMINATION_LOOP:
                for(int k=0;k<2*N;k++)
                {
#pragma HLS PIPELINE II=1
#pragma HLS UNROLL factor=4
//#pragma HLS DEPENDENCE variable=AUG inter false
                    Complex target = AUG[j][k];
                    Complex product = complex_mul(factor,pivot_row[k]);
                    Complex updated;
                    updated.re = target.re-product.re;
                    updated.im = target.im-product.im;
                    AUG[j][k] = updated;
                }
            }
        }
    }
    //========================================================//
    // OUTPUT INVERSE MATRIX
    //========================================================//
    OUTPUT_I:
    for(int i=0;i<N;i++)
    {
        OUTPUT_J:
        for(int j=0;j<N;j++)
        {
#pragma HLS PIPELINE II=1
            Complex value = AUG[i][N+j];
            out_re[i][j] = value.re;
            out_im[i][j] = value.im;
        }
    }
}
