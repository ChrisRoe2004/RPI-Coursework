//libraries
#include "Matrix.h"
#include <iostream>

//default set up
Matrix::Matrix(){ //default
    
    //sets rows and columns
    rows = 0;
    columns = 0;
    matrixData = new double *[rows];
        for (unsigned int x = 0; x < rows; x++) {
            matrixData[x] = new double[columns];
            
        }
}

//input set up
Matrix::Matrix(unsigned int aRows, unsigned int aColumns, double aFill){
    
    //sets rows and columns
    rows = aRows;
    columns = aColumns;

    //if it is not an empty matrix
    if (rows != 0 && columns != 0) {

        //create pointer matrix
        matrixData = new double *[rows];
        for (unsigned int x = 0; x < rows; x++) {
            matrixData[x] = new double[columns];
            for (unsigned int y = 0; y < columns; y++) {
                matrixData[x][y] = aFill;
                
            }
        }
    }

    //if it is an ampty matrix
    else if (rows == 0 || columns == 0) {
        
        //set rows and columns to 0
        rows = 0;
        columns = 0;
    }
}

//copy set up
Matrix::Matrix(const Matrix& m) {

    //sets rows and columns
    rows = m.num_rows();
    columns = m.num_cols();

    //if it is not am empty matrix
    if (rows != 0 && columns != 0) {

        //create pointer matrix
        matrixData = new double *[rows];
        for (unsigned int x = 0; x < rows; x++) {
            matrixData[x] = new double[columns];
            for (unsigned int y = 0; y < columns; y++) {
                matrixData[x][y] = m.matrixData[x][y];
            }
        }
    }

    //if it is an empty matrix
    else if (rows == 0 || columns == 0) {

        //sets rows and columns to 0
        rows = 0;
        columns = 0;
    }
    
}

//clear data
void Matrix::clear(){

    //clears column data
    for (unsigned int r = 0; r < rows; r++) {
        delete[] matrixData[r];
    }

    //clears row dara
    delete[] matrixData;
    
    //sets rows and columns to 0
    rows = 0;
    columns = 0;
    matrixData = nullptr;
}

//get data
bool Matrix::get(unsigned int row, unsigned int column, double &num){

    //if inside matrix
    if (row >= 0 && row <= rows - 1) {
        if (column >= 0 && column <= columns - 1) {

            //sets number to data needed
            num = matrixData[row][column];
            return true;
        }
    }
    return false;
}

//set data
bool Matrix::set(unsigned int row,unsigned int column, double num) {

    //if inside matrix
    if (row >= 0 && row <= rows - 1) {
        if (column >= 0 && column <= columns - 1) {

            //sets data to number provided
            matrixData[row][column] = num;

            return true;
        }
    }
    return false;
}

//multiply data
void Matrix::multiply_by_coefficient(double coefficient) {

    //goes through each data point
    for (unsigned int r = 0; r < rows; r++) {
        for (unsigned int c = 0; c < columns; c++) {

            //multiplies data
            matrixData[r][c] *= coefficient;
        }
    }
}

//swap row data
bool Matrix::swap_row(unsigned int source, unsigned int target) {

    //check if rows are in matrix
    if (source <= rows-1 && source >= 0) {
        if (target <= rows-1 && target >= 0) {

            //creates a temporry pointer
            double *tempPoint;

            //switches data
            *tempPoint = *matrixData[source];
            *matrixData[source] = *matrixData[target];
            *matrixData[target] = *tempPoint;

            return true;
        }
    }
    return false;
}

//transpose data
void Matrix::transpose() {

    //creates a temporary matrix with reversed dimentions
    double **tempMatrix = new double *[columns];
    for (unsigned int c = 0; c < columns; c++) {
        tempMatrix[c] = new double[rows];
    }

    //sets data in main matrix to temp matrix
    for (unsigned int r = 0; r < rows; r++) {
        for (unsigned int c = 0; c < columns; c++) {
            tempMatrix[c][r] = matrixData[r][c];
        }
    }

    //clears main matrix data
    for (unsigned int r = 0; r < rows; r++) {
        delete[] matrixData[r];
    }
    delete[] matrixData;

    //swaps column/row data
    int tempVar = rows;
    rows = columns;
    columns = tempVar;

    //sets main matrix to temp matrix
    matrixData = tempMatrix;

}

//add
bool Matrix::add(const Matrix& m) {

    //check if dimentions are the same
    if (rows == m.num_rows() && columns == m.num_cols()) {

        //goes through each data point
        for (unsigned int r = 0; r < rows; r++) {
            for (unsigned int c = 0; c < columns; c++) {

                //adds number from matrix m to main matrix
                matrixData[r][c] += m.matrixData[r][c];
            }
        }
        return true;
    }
    return false;
}

//subtract
bool Matrix::subtract(const Matrix& m) {

    //check if dimentions are the same
    if (rows == m.num_rows() && columns == m.num_cols()) {

        //goes through each data point
        for (unsigned int r = 0; r < rows; r++) {
            for (unsigned int c = 0; c < columns; c++) {

                //subtracrs number from matrix m from main matrix 
                matrixData[r][c] -= m.matrixData[r][c];
            }
        }
        return true;
    }
    return false;
}

//get row
double* Matrix::get_row(unsigned int row) {

    //default n to NULL
    double* n = new double [columns];

    //if row is in matrix
    if (row >= 0 && row <= rows-1) {
        
        for (unsigned int c = 0; c < columns - 1; c++) {
            n[c] = matrixData[row][c];
        } 
    }
    else {
        n = NULL;
    }
    return n;
}

//get column
double* Matrix::get_col(unsigned int col) {

    //default n to NUKK
    double* n = NULL;

    //if culumn is in matrix
    if (col >= 0 && col <= columns-1) {

        //sets length
        n[rows];

        //adds data to n
        for (unsigned int r = 0; r < rows; r++) {
            n[r] = matrixData[r][col];
        }
    }     
    return n;
}

//quarter
Matrix* Matrix::quarter() {

    //gets new height/width
    int h = rows - (rows/2);
    int w = columns - (columns/2);

    //temp double
    double d = 0;

    //new matrix
    Matrix* bigMatrix = new Matrix[4];
    for (unsigned int x = 0; x < 4; x++) {
        bigMatrix[x] = Matrix(h,w,d);
    }

    //goes through each and sets appropiate data
    //UL
    for (unsigned int r = 0; r < h; r++) {
        for (unsigned int c = 0; c < w; c++){
            bigMatrix[0].set(r,c,matrixData[r][c]);
        }
    }
    //UR
    for (unsigned int r = 0; r < h; r++) {
        for (unsigned int c = 0; c < w; c++){
            bigMatrix[1].set(r,c,matrixData[r][c+w]);
        }
    }
    //LL
    for (unsigned int r = 0; r < h; r++) {
        for (unsigned int c = 0; c < w; c++){
            bigMatrix[2].set(r,c,matrixData[r+h-1][c]);
        }
    }
    //LR
    for (unsigned int r = 0; r < h; r++) {
        for (unsigned int c = 0; c < w; c++){
            bigMatrix[3].set(r,c,matrixData[r+h-1][c+w]);
        }
    }
    return bigMatrix;
}

//resize
void Matrix::resize(unsigned int row, unsigned int column, double fill) {

    //creates a temportary matrix
    double **tempMatrix = new double *[row];
    for (unsigned int r = 0; r < row; r++) {
        tempMatrix[r] = new double [column];
    }
    
    //fills new matrix
    for (unsigned int r = 0; r < row; r++) {
        for (unsigned int c = 0; c < column; c++) {

            //if it has data from the main matrix
            if (c < columns && r < rows ) {
                tempMatrix[r][c] = matrixData[r][c];
            }

            //else fill with fill
            else {
                tempMatrix[r][c] = fill;
            }
        }
    }
    clear();

    //sets rows/columns
    rows = row;
    columns = column;

    //set main matrix to temp matrix
    matrixData = tempMatrix;


    
    
}

//==
bool operator==(const Matrix& m1, const Matrix& m2) {
   
    //checks if columns and rows are equal
    if (m1.num_rows() == m2.num_rows()) {
        if (m1.num_cols() == m2.num_cols()) {

            //checks if each individual value is equal
            for (int r = 0; r < m1.num_rows(); r++) {
                for (int c = 0; c < m1.num_cols(); c++) {

                    //if anything isn't qual
                    if (m1.matrixData[r][c] != m2.matrixData[r][c]) {
                        return false;
                    }
                }
            }
            return true;
        }
    }
    return false;
}

//!=
bool operator!=(const Matrix& m1, const Matrix& m2) {
    
    //checks if rows and columns are equal
    if (m1.num_rows() == m2.num_rows()) {
        if (m1.num_cols() == m2.num_cols()) {

            //goes through each row and column
            for (int r = 0; r < m1.num_rows(); r++) {
                for (int c = 0; c < m1.num_cols(); c++) {

                    //is fomething is not equal
                    if (m1.matrixData[r][c] != m2.matrixData[r][c]) {
                        return true;
                    }
                }
            }
            return false;
        }
    }
    return true;
}

//=
Matrix& Matrix::operator=(const Matrix& m) {
    if (this != &m) {
        clear();
        //sets rows and columns
        rows = m.num_rows();
        columns = m.num_cols();
        
        //if it is not am empty matrix
        if (rows != 0 && columns != 0) {
            
            
            //create pointer matrix
            matrixData = new double *[rows];
            for (unsigned int x = 0; x < rows; x++) {
                matrixData[x] = new double[columns];
                for (unsigned int y = 0; y < columns; y++) {
                    matrixData[x][y] = m.matrixData[x][y];
                }
            }
        }

        //if it is an empty matrix
        else if (rows == 0 || columns == 0) {
            
            //sets rows and columns to 0
            rows = 0;
            columns = 0;
        }
    }
    
    return *this;
    
}

//<<
std::ostream& operator<< (std::ostream& out, const Matrix& m) {
    
    //initial output (new line/matrix size)
    out << "\n";
    out << m.num_rows() << " x " << m.num_cols() << " matrix:\n";
    out << "[ ";

    //nester for loop
    for (int r = 0; r < m.num_rows(); r++) {
        for (int c = 0; c < m.num_cols(); c++) {
            out << m.matrixData[r][c] << " ";
        }

        //if the number of rows isnt the last
        if (r != m.num_rows()-1) {
            out << "\n  ";
        }
    }

    //cutoff, new line, and return
    out << "]\n";
    return out;
}