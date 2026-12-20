package hw3;

import static org.junit.jupiter.api.Assertions.assertEquals;
import org.junit.jupiter.api.Test;

class RatPolyEdgeCasesTest {
    @Test
    void additionCancelsLeadingTerms() {
        assertEquals(RatPoly.valueOf("x+1"),
                RatPoly.valueOf("x^2+1").add(RatPoly.valueOf("-x^2+x")));
    }

    @Test
    void subtractionCancelsLeadingTerms() {
        assertEquals(RatPoly.valueOf("2"),
                RatPoly.valueOf("x^2+3").sub(RatPoly.valueOf("x^2+1")));
    }

    @Test
    void zeroDividedByNonzeroConstant() {
        assertEquals(RatPoly.ZERO, RatPoly.ZERO.div(RatPoly.valueOf("2")));
    }

    @Test
    void constructorProtectsCoefficientArray() {
        RatNum[] coefficients = {new RatNum(2)};
        RatPoly polynomial = new RatPoly(coefficients);
        coefficients[0] = new RatNum(5);
        assertEquals(RatPoly.valueOf("2"), polynomial);
    }
}
