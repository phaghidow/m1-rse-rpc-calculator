/* calculator.x : RPC Interface Definition for a Simple Calculator */

program CALCULATOR_PROG {
    version CALCULATOR_VERS {
        float ADD(floatpair) = 1;
        float SUB(floatpair) = 2;
        float MUL(floatpair) = 3;
        float DIV(floatpair) = 4;
        float POW(floatpair) = 5;
        float MOD(floatpair) = 6;
        float SQRT(floatpair) = 7;
    } = 1;
} = 0x31234567;

/* Type definition for a pair of operands */
struct floatpair {
    float a;
    float b;
};