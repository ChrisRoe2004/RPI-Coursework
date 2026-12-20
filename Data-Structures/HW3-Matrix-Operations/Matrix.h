#ifndef __Matrix_h_
#define __Matrix_h_
#include <iostream>

class Matrix {
    public:
        Matrix();
        Matrix(unsigned int aRows, unsigned int aColumns, double aFill);
        Matrix(const Matrix& m);
        
        //GETTERS
        int num_rows() const{
            return rows;
        }
        int num_cols() const{
            return columns;
        }
        
        //MODIFERS
        void clear();
        bool set(unsigned int row, unsigned int column, double num);
        void multiply_by_coefficient(double coefficient);
        bool swap_row(unsigned int source, unsigned int target);
        void transpose();
        bool add(const Matrix& m);
        bool subtract(const Matrix& m);
        void resize(unsigned int row, unsigned int column, double fill);

        //ACCESSORS
        bool get(unsigned int row, unsigned int column, double &num);
        double* get_row(unsigned int row);
        double* get_col(unsigned int col);
        Matrix* quarter();

        //POINTERS
        double **matrixData;

        //DECONSTRUCTOR
        ~Matrix() {
            if (matrixData != NULL) {
                clear();
            }    
        }

        //OPERATORS
        Matrix& operator=(const Matrix& m);
    private:
        int rows;
        int columns;


};

//OPERATORS
bool operator==(const Matrix& m1, const Matrix& m2);
bool operator!=(const Matrix& m1, const Matrix& m2);
std::ostream& operator<< (std::ostream& out, const Matrix& m);







#endif