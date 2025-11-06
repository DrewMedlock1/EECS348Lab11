// Lab11 OOP Matrix calculator by Drew Medlock

#include <algorithm> // uses for swap and max functions
#include <climits> // uses for INT_MAX and INT_MIN for range of possible values
#include <cstddef> // used for size_t typedef
#include <ios> // used for streamsize
#include <iostream> // used for basic in out
#include <limits> // used for numeric_limits
#include <sstream> // used for istringstream to convert string to stream
#include <stdexcept> // used for throwing exceptions
#include <vector> // used for vectors that handle memory and store data
#include <fstream> // used for reading from a file
#include <string> // used for strings and their methods
#include <tuple> // used for tuples and tuple unpacking into variables

using namespace std; // uses the namespace std to make using standard C library functions easier


class Matrix{ // class matrix that holds the data and follows OOP
    private:
        vector<vector<int>> elements; // keeps the vector that holds the matrix private
        size_t longest_element_length(){ // this is used for generating a size value that specifies how many digits the longest value has for printing
            size_t max_width = 0;
            for (const vector<int>& row : elements){
                for (const int& element : row){
                    size_t element_width = to_string(element).length();
                    max_width = max(max_width, element_width);
                }
            }
            return max_width;
        }
    public:
        Matrix() = default; // default constructor
        Matrix(vector<vector<int>> elements) : elements(elements){} // takes in an array of elements and assigns it to the elements private value
        void display(){ // used for printing out the matrix
            int max_width = longest_element_length();
            for (const vector<int>& row : elements){
                cout << '\t';
                for (const int& element : row){
                    printf("%*d ", max_width, element); // * dynamically specifies the length of the elements for better formatted printing
                }
                cout << endl;
            }
            cout << endl;
        }
        Matrix operator + (const Matrix& other_matrix){ // overloading the + operator to add 2 matrices
            Matrix output(elements); // start a new matrix from the elements of the current, then add the others matrix to it
            for (int i = 0; i < elements.size(); i++){
                for (int j = 0; j < elements.size(); j++){
                    output.elements[i][j] = output.elements[i][j] + other_matrix.elements[i][j]; 
                }
            }
            return output;
        }
        Matrix operator * (const Matrix& other_matrix){ // overloading the * operator to multiply two matrices
            vector<vector<int>> output_elements(elements.size(), vector<int>(elements.size(), 0));
            for (int i = 0; i < elements.size(); i++){
                for (int j = 0; j < elements.size(); j++){
                    int value = 0;
                    for (int k = 0; k < elements.size(); k++){
                        value = value + elements[i][k] * other_matrix.elements[k][j];
                        
                    }
                    output_elements[i][j] = value;
                }
            }
            return Matrix(output_elements);
        }
        void sum_diagonals(){ // function that sums the main and second diagonals and prints the result
            int main_diag = 0;
            int second_diag = 0;
            int j = elements.size()-1;
            for (int i = 0; i < elements.size(); i++){
                main_diag += elements[i][i];
                second_diag += elements[i][j];
                j--;
            }
            cout << "Sum of Main Diagonal: " << main_diag << endl;
            cout << "Sum of Secondary Diagonal: " << second_diag << endl;
        }
        Matrix swap_rows(int row1 = 0, int row2 = 1){ // swaps the rows with swap function if the rows are valid
            Matrix swapped_matrix(elements);
            if (row1 < 0 or row2 < 0 or row1 > swapped_matrix.elements.size()-1 or row2 > swapped_matrix.elements.size()-1){
                cerr << "Provided indices are outside of the range of the matrix" << endl;
                throw out_of_range("User provided indices are outside range.");
            }
            swap(swapped_matrix.elements[row1], swapped_matrix.elements[row2]);
            return swapped_matrix;
        }
        Matrix swap_columns(int column1 = 0, int column2 = 1){ // swaps the columns with swap function if col indices are valid
            Matrix swapped_matrix(elements);
            if (column1 < 0 or column2 < 0 or column1 > swapped_matrix.elements.size()-1 or column2 > swapped_matrix.elements.size()-1){
                cerr << "Provided indices are outside of the range of the matrix" << endl;
                throw out_of_range("User provided indices are outside range.");
            }
            for (int i = 0; i < swapped_matrix.elements.size(); i++){
                swap(swapped_matrix.elements[i][column1],(swapped_matrix.elements[i][column2])); // swaps each individual value 1 by 1
            }
            return swapped_matrix;
        }
        Matrix update_value(int row = 0, int column = 0, int value = 100){ // updates a value if the provided indices are valid
            Matrix updated_matrix(elements); // i chose to have it not modify the original, as the instructions didn't specify exactly for updating, so I am following procedure for swapping
            if (row < 0 or column < 0 or row > updated_matrix.elements.size()-1 or column > updated_matrix.elements.size()-1){
                cerr << "Provided indices are outside of the range of the matrix" << endl;
                throw out_of_range("User provided indices are outside range.");
            }
            updated_matrix.elements[row][column] = value;
            return updated_matrix;
        }

        int matrix_size(){ // this returns the size of the matrix n of an nxn matrix to follow OOP and stop outside functions from accessing the elements
            return elements.size();
        }
};

vector<vector<int>> read_matrix(ifstream& input_file, const size_t& size){ // function for reading a matrix from a given filestream
    vector<vector<int>> matrix(size, vector<int>()); // creates a vector containing n empty vectors where n = size
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            int next_int;
            input_file >> next_int;
            matrix[i].push_back(next_int);
        }
    }
    return matrix;
}


tuple<Matrix, Matrix> read_file(string filename){ // function for reading a file given a filename
    ifstream input_file(filename);
    if (!input_file){
        cerr << "Was unable to open file named: " << filename << endl;
        throw runtime_error("File Not Found");
    }
    size_t size = 0;
    input_file >> size;
    if (size < 1){
        cerr << "Size listed in file is smaller than supported." << endl;
        throw runtime_error("Invalid input from file.");
    }
    vector<vector<int>> elements1, elements2;
    elements1 = read_matrix(input_file, size);
    elements2 = read_matrix(input_file, size);
    Matrix matrix1(elements1);
    Matrix matrix2(elements2);

    return make_tuple(matrix1, matrix2); // makes a tuple as a convenient way to return 2 matrices
}

int get_int_input(int lower_range, int upper_range, bool allow_blank = true){ // a helper function for getting integer input from users
    int valid_input = 0;
    string input = ""; // stores the user input in a string then creates a filestream to extract from
    int output = 0;
    while (!valid_input){ // goes until they give a valid integer
        getline(cin, input);
        if (input.length() == 0 and allow_blank){ // if the user leaves this blank it'll return -1 to signal that it was empty
            valid_input = 1;
            return -1;
        }
        istringstream in_line(input);
        in_line >> output;
        if (in_line.fail() or output > upper_range or output < lower_range){
            cout << "Invalid input. Enter an integer between " << lower_range << " and " << upper_range << "." << endl;
            in_line.clear(); // clears the fail bit
            in_line.ignore(numeric_limits<streamsize>::max(), '\n'); // clears the in_line  stream to the newline
        } else {
            valid_input = 1;
        }
    }
    return output;
}

char get_char_input(){ // a helper function for getting char input from users
    int valid_input = 0;
    string input = ""; // stores it in a string
    char output = 0;
    while (!valid_input){
        getline(cin, input);
        istringstream in_line(input);
        in_line >> output;
        if (in_line.fail() or input.length() == 0 or input.length() > 1){ // makes sure that they only input one char
            cout << "Invalid input. Enter a character from list: " << endl;
            in_line.clear(); // clears the fail bit
            in_line.ignore(numeric_limits<streamsize>::max(), '\n'); // clears the in_line  stream to the newline
        } else {
            valid_input = 1;
        }
    }
    return output;
}

int main(){
    cout << "Enter a filename: ";
    string filename;
    getline(cin, filename);
    try{
        auto read = read_file(filename); // this gets the tuple from the read_file function
        Matrix matrix1, matrix2;
        tie(matrix1, matrix2) = read; // this unpacks the tuple to the matrix1 and matrix2 variables
        cout << "Matrix 1: " << endl;
        matrix1.display();
        cout << "Matrix 2: " << endl;
        matrix2.display();
        char input = 0;
        while (input != 'q'){ // runs until user specifies quitting
            cout << "Operations:\n" << "1: Add the matrices\n" << "2: Multiply the matrices\n" << "3: Sum the diagonal elements\n" << "4: Swap matrix rows\n"
            << "5: Swap matrix columns\n" << "6: Update element\n" << "q: Quit the program\n";
            cout << "Enter operation: ";
            input = get_char_input();
            switch (input){
                case '1': // adding matrices
                    (matrix1 + matrix2).display();
                    break;
                case '2': // multiplying matrices
                    (matrix1*matrix2).display();
                    break;
                case '3': // summing diagonals
                    cout << "Matrix 1 Diagonal Sums: " << endl;
                    matrix1.sum_diagonals();
                    cout << "Matrix 2 Diagonal Sums: " << endl;
                    matrix2.sum_diagonals();
                    break;
                case '4': // swapping rows
                    cout << "Enter matrix to perform swap on: "; // uesr has to enter which matrix
                    int matrix;
                    matrix = get_int_input(1, 2, false);
                    cout << "Specify rows? (y/n): "; // user can choose not to specify which rows, which will use defaults of row1 = 0, row2 = 1
                    char specify_rows;
                    specify_rows = 0;
                    while (specify_rows != 'y' and specify_rows != 'n'){
                        specify_rows = get_char_input();
                    }
                    if (specify_rows == 'n'){
                        if (matrix == 1){
                            matrix1.swap_rows().display();
                        } else {
                            matrix2.swap_rows().display();
                        }
                    } else {
                        cout << "Enter the first row to swap: "; 
                        int row1;
                        row1 = get_int_input(0, matrix1.matrix_size()-1, false);
                        cout << "Enter the second row to swap: "; 
                        int row2;
                        row2 = get_int_input(0, matrix1.matrix_size()-1, false);
                        if (matrix == 1){
                            matrix1.swap_rows(row1, row2).display();
                        } else {
                            matrix2.swap_rows(row1, row2).display();
                        }
                    }
                    break;
                case '5': // swapping columns
                    cout << "Enter matrix to perform swap on: ";
                    int matrix_col;
                    matrix_col = get_int_input(1, 2, false);
                    cout << "Specify columns? (y/n): ";
                    char specify_col;
                    specify_col = 0;
                    while (specify_col != 'y' and specify_col != 'n'){
                        specify_col = get_char_input();
                    }
                    if (specify_col == 'n'){
                        if (matrix_col == 1){
                            matrix1.swap_columns().display();
                        } else {
                            matrix2.swap_columns().display();
                        }
                    } else {
                        cout << "Enter the first column to swap: "; 
                        int col1;
                        col1 = get_int_input(0, matrix1.matrix_size()-1, false);
                        cout << "Enter the second column to swap: "; 
                        int col2;
                        col2 = get_int_input(0, matrix1.matrix_size()-1, false);
                        if (matrix_col == 1){
                            matrix1.swap_columns(col1, col2).display();
                        } else {
                            matrix2.swap_columns(col1, col2).display();
                        }
                    }
                    break;
                case '6': // updating values
                    cout << "Enter matrix to perform update: ";
                    int matrix_update;
                    matrix_update = get_int_input(1, 2, false);
                    cout << "Specify pos and value? (y/n): ";
                    char specify_update;
                    specify_update = 0;
                    while (specify_update != 'y' and specify_update != 'n'){
                        specify_update = get_char_input();
                    }
                    if (specify_update == 'n'){
                        if (matrix_update == 1){
                            matrix1.update_value().display();
                        } else {
                            matrix2.update_value().display();
                        }
                    } else {
                        cout << "Enter the row to update: "; 
                        int row;
                        row = get_int_input(0, matrix1.matrix_size()-1, false);
                        cout << "Enter the column to update: "; 
                        int col;
                        col = get_int_input(0, matrix1.matrix_size()-1, false);
                        cout << "Enter the new value: ";
                        int value;
                        value = get_int_input(INT_MIN, INT_MAX);
                        if (matrix_update == 1){
                            matrix1.update_value(row, col, value).display();
                        } else {
                            matrix2.update_value(row, col, value).display();
                        }
                    }
                    break;
                case 'q': // user quitting
                    cout << "Exiting..." << endl;
                    break;
                default: // if char provided wasn't on list
                    cout << "Invalid input. Enter a character from list." << endl;
                    
            }
        }
    } catch (runtime_error){ // this is if the file didn't open
        cout << "Exiting Program...";
    }
}