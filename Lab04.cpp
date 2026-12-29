/*******************************
 * Автор:   Полудинцев Никита  *
 * Задание: Обработка массивов *
 * Вариант: 23                 *
 ******************************/

#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

int main() {
  const int maxSize = 20;
  const int maxValue = 1000;
  const int maxDiagonals = 2 * maxSize - 1;
  int matrix[maxSize][maxSize];
  int diagonalSums[maxDiagonals] = {};
  int rowCount, columnCount, diagonalCount, diagonalIndex, maxSum;

  cout << "Rows and columns (1-20): ";
  cin >> rowCount;
  if (!cin || (!cin.eof() && !isspace(cin.peek()))) {
    cout << "INVALID\n";
    return 1;
  }
  cin >> columnCount;
  if (!cin || (!cin.eof() && !isspace(cin.peek())) || rowCount < 1 || rowCount > maxSize
    || columnCount < 1 || columnCount > maxSize) {
    cout << "INVALID\n";
    return 1;
  }

  cout << "Enter matrix values row by row:\n";
  for (int rowIndex = 0; rowIndex < rowCount; ++rowIndex) {
    for (int columnIndex = 0; columnIndex < columnCount; ++columnIndex) {
      cin >> matrix[rowIndex][columnIndex];
      if (!cin || (!cin.eof() && !isspace(cin.peek()))
        || matrix[rowIndex][columnIndex] < -maxValue
        || matrix[rowIndex][columnIndex] > maxValue) {
        cout << "INVALID\n";
        return 1;
      }
    }
  }

  diagonalCount = rowCount + columnCount - 1;
  for (int rowIndex = 0; rowIndex < rowCount; ++rowIndex) {
    for (int columnIndex = 0; columnIndex < columnCount; ++columnIndex) {
      // The offset is constant along a diagonal; shifting it permits array indices.
      diagonalIndex = columnIndex - rowIndex + rowCount - 1;
      diagonalSums[diagonalIndex] += matrix[rowIndex][columnIndex];
    }
  }

  maxSum = diagonalSums[0];
  for (int sumIndex = 1; sumIndex < diagonalCount; ++sumIndex) {
    if (diagonalSums[sumIndex] > maxSum) {
      maxSum = diagonalSums[sumIndex];
    }
  }

  cout << "\nMatrix:\n";
  for (int rowIndex = 0; rowIndex < rowCount; ++rowIndex) {
    for (int columnIndex = 0; columnIndex < columnCount; ++columnIndex) {
      cout << setw(6) << matrix[rowIndex][columnIndex];
    }
    cout << "\n";
  }

  cout << "Diagonal sums (offset: sum):\n";
  for (int sumIndex = 0; sumIndex < diagonalCount; ++sumIndex) {
    cout << sumIndex - rowCount + 1 << ": " << diagonalSums[sumIndex] << "\n";
  }
  cout << "Maximum sum: " << maxSum << endl;

  return 0;
}

