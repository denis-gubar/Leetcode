static int const MOD = 1'000'000'007;
template<typename T>
struct TransformationMatrix
{
    unsigned int SIZE;
    T* Matrix;
    unique_ptr<T[]> data;
    TransformationMatrix(unsigned int SIZE): SIZE(SIZE)
    {
        data = make_unique_for_overwrite<T[]>(SIZE * SIZE);
        Matrix = &data[0];
        zero(Matrix);
    }
    void zero(T* A)
    {
        memset(A, 0, sizeof(T) * SIZE * SIZE);
    }
    void identity(T* A)
    {
        zero(A);
        for (unsigned int i = 0; i < SIZE; ++i)
            A[i * SIZE + i] = 1;
    }
    void copy(T* result, T* const A)
    {
        memcpy(result, A, sizeof(T) * SIZE * SIZE);
    }
    void multiply(T* result, T* const A, T* const B)
    {
        T* c = result;
        for (unsigned int i = 0, pos = 0; i < SIZE; ++i)
        {
            memset(c, 0, sizeof(T) * SIZE);
            T* b = B;
            for (unsigned int k = 0; k < SIZE; ++k, ++pos)
            {
                for (unsigned int j = 0; j < SIZE; ++j)
                    //c[j] += A[pos] * b[j];
                    c[j] = (c[j] + 1LL * A[pos] * b[j]) % MOD;
                b += SIZE;
            }
            c += SIZE;
        }
    }
    void multiplyVector(T* result, T* const A, T* const B)
    {
        memset(result, 0, sizeof(T) * SIZE);
        for (int r = 0, pos = 0; r < SIZE; ++r)
            for (int c = 0; c < SIZE; ++c, ++pos)
                //result[r] += A[pos] * B[r];
                result[r] = (result[r] + 1ULL * A[pos] * B[r]) % MOD;
    }
    void power(T* result, size_t N)
    {
        if (N == 0)
        {
            identity(result);
            return;
        }
        if (N == 1)
        {
            copy(result, Matrix);
            return;
        }
        auto a_ = make_unique_for_overwrite<T[]>(SIZE * SIZE);
        auto temp_ = make_unique_for_overwrite<T[]>(SIZE * SIZE);
        T* A = &a_[0];
        T* temp = &temp_[0];
        copy(A, Matrix);
        identity(result);
        while (N)
        {
            if (N & 1)
            {
                multiply(temp, result, A);
                copy(result, temp);
            }
            multiply(temp, A, A);
            copy(A, temp);
            N >>= 1;
        }
    }
};
class Solution {
public:
    int zigZagArrays(int N, int L, int R) {
        R -= L; //L = 0
        int const SIZE = 2 * (R + 1);
        TransformationMatrix<int> M(SIZE);
        for (int i = 0; i < SIZE / 2; ++i)
        {
            for (int j = i + 1; j < SIZE / 2; ++j)
                M.Matrix[i * SIZE + SIZE / 2 + j] = 1;
            for (int j = 0; j < i; ++j)
                M.Matrix[(i + SIZE / 2) * SIZE + j] = 1;
        }
        auto a_ = make_unique_for_overwrite<int[]>(SIZE * SIZE);
        int* A = &a_[0];
        auto b_ = make_unique_for_overwrite<int[]>(SIZE);
        int* B = &b_[0];
        fill(&B[0], &B[0] + SIZE, 1);
        auto c_ = make_unique_for_overwrite<int[]>(SIZE);
        int* C = &c_[0];
        M.zero(A);
        M.power(A, N - 1);
        long long result = 0;
        M.multiplyVector(C, A, B);
        for (int i = 0; i < SIZE; ++i)
            result += C[i];
        return result % MOD;
    }
};
