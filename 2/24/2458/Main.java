import java.math.BigDecimal;
import java.math.RoundingMode;
import java.text.DecimalFormat;
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        BigDecimal a = scanner.nextBigDecimal();
        BigDecimal b = scanner.nextBigDecimal();
        a = a.divide(b, 10, RoundingMode.HALF_UP);
        DecimalFormat df = new DecimalFormat("0.0000000000");
        System.out.println(df.format(a));
        scanner.close();
    }
}