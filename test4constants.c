int main() {
    int a;
    int b;
    int c;
    int result;

    a = 4 + 6;
    b = 3 * 5;
    c = 10 - 2;
    result = a + b;

    if (result > 10) {
        result = result + 1;
    } else {
        result = result - 1;
    }

    return result;
}
