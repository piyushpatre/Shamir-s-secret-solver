#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ROOTS 10  // Maximum number of roots for test cases

// Converts a string number in a given base to a decimal long long integer
long long convertToDecimal(const char *numberStr, int base) {
    return strtoll(numberStr, NULL, base);
}

// Performs Lagrange interpolation to find the constant term (secret) of the polynomial
// Inputs:
//   rootCount - number of known roots (k)
//   xValues   - array of x coordinates (roots)
//   yValues   - array of y coordinates (evaluated polynomial value at roots)
// Returns:
//   The secret (constant term) evaluated at x=0
double reconstructSecret(int rootCount, long long xValues[], long long yValues[]) {
    double secret = 0.0;
    int i, j;

    // For each known root
    for (i = 0; i < rootCount; i++) {
        double term = yValues[i];

        // Calculate the Lagrange basis polynomial for x=0
        for (j = 0; j < rootCount; j++) {
            if (i != j) {
                term *= (0.0 - xValues[j]) / (xValues[i] - xValues[j]);
            }
        }
        secret += term;  // Sum contributions from each basis
    }
    return secret;
}

int main() {
    // --- Sample Test Case 1 ---
    int n1 = 4, k1 = 3;
    long long xRoots1[MAX_ROOTS] = {1, 2, 3};  // Root x-coordinates
    int bases1[MAX_ROOTS] = {10, 2, 10};       // Number bases for y-values
    char *encodedValues1[MAX_ROOTS] = {"4", "111", "12"};

    long long yValues1[MAX_ROOTS];
    int i;
    // Decode y-values from given bases to decimal
    for (i = 0; i < k1; i++) {
        yValues1[i] = convertToDecimal(encodedValues1[i], bases1[i]);
    }
    // Reconstruct and output the secret (constant term) for test case 1
    double secret1 = reconstructSecret(k1, xRoots1, yValues1);
    printf("Test Case 1 Secret: %.0f\n", secret1);

    // --- Sample Test Case 2 ---
    int n2 = 10, k2 = 7;
    long long xRoots2[MAX_ROOTS] = {1, 2, 3, 4, 5, 6, 7};
    int bases2[MAX_ROOTS] = {6, 15, 15, 16, 8, 3, 3};
    char *encodedValues2[MAX_ROOTS] = {
        "13444211440455345511",
        "aed7015a346d635",
        "6aeeb69631c227c",
        "e1b5e05623d881f",
        "316034514573652620673",
        "2122212201122002221120200210011020220200",
        "20120221122211000100210021102001201112121"
    };

    long long yValues2[MAX_ROOTS];
    int j;
    // Decode y-values for test case 2
    for (j = 0; j < k2; j++) {
        yValues2[j] = convertToDecimal(encodedValues2[j], bases2[j]);
    }
    // Reconstruct and output the secret for test case 2
    double secret2 = reconstructSecret(k2, xRoots2, yValues2);
    printf("Test Case 2 Secret: %.0f\n", secret2);

    return 0;
}

