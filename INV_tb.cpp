#include "INV.h"
using namespace std;
//===========================================================================//
int main()
{
	static fp Ar_mat[N][N];
	static fp Ai_mat[N][N];
	static fp invAr_mat[N][N];
	static fp invAi_mat[N][N];
	static fp invAr_mat_result[N][N];
	static fp invAi_mat_result[N][N];

#pragma HLS ARRAY_PARTITION variable=Ar_mat complete
#pragma HLS ARRAY_PARTITION variable=Ai_mat complete
#pragma HLS ARRAY_PARTITION variable=invAr_mat complete
#pragma HLS ARRAY_PARTITION variable=invAi_mat complete
#pragma HLS ARRAY_PARTITION variable=invAr_mat_result complete
#pragma HLS ARRAY_PARTITION variable=invAi_mat_result complete
	cout << "-----------------------------------------------" << endl;
	//
	FILE *fp_Ar = fopen("Ar.bin", "rb");
	if (fp_Ar == NULL)printf("Ar.bin!\n");
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			fread(&Ar_mat[j][i], sizeof(float),1,fp_Ar);
	fclose(fp_Ar);
	cout << "-----------------------------------------------" << endl;
	FILE *fp_Ai = fopen("Ai.bin", "rb");
	if (fp_Ai == NULL)printf("Ai.bin!\n");
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			fread(&Ai_mat[j][i], sizeof(float),1,fp_Ai);
	fclose(fp_Ai);
	cout << "-----------------------------------------------" << endl;
	FILE *fp_invAr = fopen("invAr.bin", "rb");
	if (fp_invAr == NULL)printf("invAr.bin!\n");
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			fread(&invAr_mat[j][i], sizeof(float),1,fp_invAr);
	fclose(fp_invAr);
	cout << "-----------------------------------------------" << endl;
	FILE *fp_invAi = fopen("invAi.bin", "rb");
	if (fp_invAi == NULL)printf("invAi.bin!\n");
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			fread(&invAi_mat[j][i], sizeof(float),1,fp_invAi);

	fclose(fp_invAi);
	cout << "end load " << endl;
	//===========================================================================//
	inv(Ar_mat,Ai_mat,invAr_mat_result,invAi_mat_result);
	fp diff;
	fp eps = 1e-3;
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
		{
				diff = fabs(100*(invAr_mat[i][j] - invAr_mat_result[i][j])/invAr_mat[i][j]);
				if(diff >= 1)
				{
					cout << " ," << invAr_mat[i][j] << " ," << invAr_mat_result[i][j] << endl;
					cout << " diff_real =  " << diff << endl;
				}

				diff = fabs(100*(invAi_mat[i][j] - invAi_mat_result[i][j])/(invAi_mat[i][j]+eps));
				if(diff >= 1)
				{
					cout << " ," << invAi_mat[i][j] << " ," << invAi_mat_result[i][j] << endl;
					cout << " diff_imag =  " << diff << endl;
				}
		}
	cout << "end process " << endl;
	cout << "-----------------------------------------------" << endl;
	return 0;
}

