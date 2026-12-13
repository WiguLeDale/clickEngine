#ifndef GMATRIXBASE_H
#define GMATRIXBASE_H

// stl
#include <cmath>
#include <iostream>
#include <stdlib.h>
#include <vector>

namespace engmath{

template<size_t r,size_t c>
class GMatrixBase
{
public:
    // Constructor
    GMatrixBase();
    explicit GMatrixBase(size_t rows,size_t cols,double scalar=0.0);

    // Methods
    size_t rows() const;
    size_t cols() const;

    const double& operator[](size_t index) const;
    double& operator[](size_t index);

    const double& at(size_t row,size_t col) const;
    double& at(size_t row,size_t col);

    virtual const double* data() const = 0;
    virtual double* data() = 0;

    bool isSquare() const;

    GMatrixBase<r,c> multiply(const GMatrixBase& other) const;
    void add(const GMatrixBase& other) const;
    void subtract(const GMatrixBase& other) const;

    void rowSwap(size_t row1, size_t row2);
    static GMatrixBase<r,c> identity();

    GMatrixBase<r,c> transpose() const;
    double determinant(const GMatrixBase &U=GMatrixBase<r,c>(),int32_t swaps=1) const;
    GMatrixBase<r,c> invert() const;
    bool LUdecompose(GMatrixBase& U, GMatrixBase& L, std::vector<size_t>& p,int32_t &swaps) const;

    // Operators
    GMatrixBase<r,c> operator*(const GMatrixBase& other) const;
    GMatrixBase<r,c> operator+(const GMatrixBase& other) const;
    GMatrixBase<r,c> operator-(const GMatrixBase& other) const;


private:
    size_t m_rows;
    size_t m_cols;
    std::vector<double> forwardSub(const GMatrixBase& L,const std::vector<double>& b);
    std::vector<double> backSub(const GMatrixBase& U,const std::vector<double>& y);
    // TODO : gérer les prints
    friend std::ostream& operator<<(std::ostream& os, const GMatrixBase<r,c>& matrix);
};

// Constructors --------------------------------------------------------------//
template<size_t r, size_t c>
inline GMatrixBase<r,c>::GMatrixBase()
    : m_rows(r)
    , m_cols(c)
{}

template<size_t r, size_t c>
inline GMatrixBase<r, c>::GMatrixBase(size_t rows, size_t cols, double scalar)
    : m_rows(r)
    , m_cols(c)
{}

// Methods -------------------------------------------------------------------//
template<size_t r, size_t c>
inline const double &GMatrixBase<r, c>::operator[](size_t index) const
{
    return data()[index];
}

template<size_t r, size_t c>
inline double &GMatrixBase<r, c>::operator[](size_t index)
{
    return data()[index];
}

template<size_t r, size_t c>
inline const double& GMatrixBase<r, c>::at(size_t row, size_t col) const
{
    return data()[row*m_cols+col];
}

template<size_t r, size_t c>
inline double &GMatrixBase<r, c>::at(size_t row, size_t col)
{
    return data()[row*m_cols+col];
}

template<size_t r, size_t c>
inline bool GMatrixBase<r, c>::isSquare() const
{
    if(m_rows == m_cols)
        return true;

    return false;
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::multiply(const GMatrixBase &other) const
{
    if(m_cols != other.rows())
        return GMatrixBase<r,c>();

    GMatrixBase<r,c> tmp;
    for(size_t i=0;i<m_rows;i++)
    {
        for(size_t j=0;j<m_cols;j++)
        {
            double sum;

            for(size_t k=0;k<m_cols;k++)
                sum += data()[i*m_cols+k] * other. at(k*m_cols+j);

            tmp->at(i,j) = sum;
        }
    }

    return tmp;
}

template<size_t r, size_t c>
inline void GMatrixBase<r, c>::rowSwap(size_t row1, size_t row2)
{
    for(size_t i=0;i<m_cols;i++)
    {
        double tmp = data()[row1*m_cols+i];
        data()[row1*m_cols+i] = data()[row2*m_cols+i];
        data()[row2*m_cols+i] = tmp;
    }
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::identity()
{
    GMatrixBase<r,c> tmp;

    for(size_t i=0;i<r;i++)
        tmp[i*c+i] = 1.0;

    return tmp;
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::transpose() const
{
    GMatrixBase<r,c> tmp;

    for(size_t i=0;i<m_rows;i++)
        for(size_t j=0;j<m_cols;j++)
            tmp[i*tmp.m_cols+j] = data()[j*m_cols+i];

    return tmp;
}

template<size_t r, size_t c>
inline double GMatrixBase<r, c>::determinant(const GMatrixBase& U,int32_t swaps) const
{
    if(m_rows == m_cols == 1)
        // TODO :

    /// Sarrus rank 2
    if(m_rows == m_cols == 2)
    {
        double ii = data()[0];
        double ij = data()[1];
        double ji = data()[2];
        double jj = data()[3];
        return ii*jj - ji*ij;
    }

    if(m_rows == m_cols==3)
    {
        double ii = data()[0];
        double ij = data()[1];
        double ik = data()[2];
        double ji = data()[3];
        double jj = data()[4];
        double jk = data()[5];
        double ki = data()[6];
        double kj = data()[7];
        double kk = data()[8];

        return ii*jj*kk + ij*jk*ki + ji*kj*ik - ik*jj*ki - ij*ji*kk - ii*jk*kj;
    }

    // TODO : sarrus 4*4 le jour ou ce sera utile.

    if(m_rows>3)
    {
        double determinant;

        for(size_t i=0;i<U.m_rows;i++)
            determinant += U[i*U.m_cols+i];

        return swaps*determinant;
    }

    return 0.0;
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::invert() const
{
    /// ref : https://johnfoster.pge.utexas.edu/numerical-methods-book/LinearAlgebra_LU.html
    // TODO : il faut refactoriser cette merde, trop de variables inutiles
    int32_t swaps = 0;
    GMatrixBase<r,c> U;
    GMatrixBase<r,c> L;
    std::vector<size_t> p;
    LUdecompose(U,L,p,swaps);

    if( isinf(1.0/determinant(U,swaps)) )
        return GMatrixBase();

    /// solve the inverse
    GMatrixBase<r,c> B = identity();
    GMatrixBase<r,c> Y;
    GMatrixBase<r,c> inv;

    // TODO :
//    forwardSub();
//    return backSub();
    /// forward sub
    for(size_t k=0;k<m_rows;k++)
    {
        Y[0*Y.m_cols+k] = B[0*B.m_cols+k] / L[0*L.m_cols+0];

        for(size_t i=1;i<m_cols;i++)
        {
            double sum = 0.0;

            // i-1?
            for(size_t j=0;j<i;j++)
                sum = L[i*L.m_cols+j] * Y[j*Y.m_cols+k];

            Y[i*Y.m_cols+k] = (B[i*B.m_cols+k - sum]) / L[i*L.m_cols+i];
        }

        /// Back sub
        size_t n = inv.m_rows-1;
        inv[n*m_cols+k] = Y[n*Y.m_cols+k] / U[n*U.m_cols+n];

        for(ssize_t i=m_rows-1;i>-1;i--)
        {
            double sum = 0.0;

            // n?
            for(size_t j=i+1;j<n+1;j++)
                sum += U[i*U.m_cols+j] * inv[j*inv.m_cols+k];

            inv[i*inv.m_cols+k] = (Y[i*Y.m_cols+k] - sum) / U[i*U.m_cols+i];
        }
    }

    return inv;
}

template<size_t r, size_t c>
inline bool GMatrixBase<r, c>::LUdecompose(GMatrixBase& U, GMatrixBase& L,std::vector<size_t>& p,int32_t& swaps) const
{
    /// ref : https://johnfoster.pge.utexas.edu/numerical-methods-book/LinearAlgebra_LU.html
    // TODO a tester :) no way ça marche avec toutes les matrices.
    // TODO : assert
    if(m_rows != m_cols)
        return false;

    /// init U,L and p
    U = this;
    L = identity();
    swaps=1;

    for(size_t i=0;i<m_rows;i++)
        p.push_back(i);

    /// matrix inverse solve
    for(size_t i=0;i<m_rows;i++)
    {
        size_t k=i;

        while(U[i*m_cols*i] == 0)
        {
            /// swap vector value
            size_t tmp = p[i];
            p[i] = p[k+1];
            p[k+1] = tmp;
//            swaps +=1;
            /// Swap matrix
            U.swapRows(i,k+1);

            k++;
            if(k>=m_cols)
                return false;

            /// for determinan sign
            swaps = -swaps;
        }

        for(size_t j=i+1;j<m_cols;j++)
        {
            L[j*m_cols+i] = U[j*m_cols+i]/U[i*m_cols*i];

            for(size_t z=0;z<m_cols;z++)
                U[j*m_cols+z] = U[j*m_cols+z] - L[j*m_cols+i]*U[i*m_cols+z];
        }
    }

    return true;
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::operator+(const GMatrixBase &other) const
{
    if(m_cols != other.m_cols
            || m_rows != other.m_rows)
        return GMatrixBase<r,c>();

    GMatrixBase<r,c> tmp;

    for(size_t i=0;i<m_rows;i++)
        for(size_t j=0;j<m_cols;j++)
            tmp[i*m_cols+j] = data()[i*m_cols+j] + other.m_data[i*m_cols+j];

    return tmp;
}

template<size_t r, size_t c>
inline GMatrixBase<r,c> GMatrixBase<r, c>::operator-(const GMatrixBase& other) const
{
    if(m_cols != other.m_cols
            || m_rows != other.m_rows)
        return GMatrixBase<r,c>();

    GMatrixBase<r,c> tmp;

    for(size_t i=0;i<m_rows;i++)
        for(size_t j=0;j<m_cols;j++)
            tmp[i*m_cols+j] = data()[i*m_cols+j] - other.m_data[i*m_cols+j];

    return tmp;
}

// Private methods -------------------------------------------------------------
template<size_t r, size_t c>
inline std::vector<double> GMatrixBase<r, c>::forwardSub(const GMatrixBase &L,
                                                         const std::vector<double> &b)
{

}

template<size_t r, size_t c>
inline std::vector<double> GMatrixBase<r, c>::backSub(const GMatrixBase &U, const std::vector<double> &y)
{

}

} // engmath

#endif // GMATRIXBASE_H
