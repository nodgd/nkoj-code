import java.util.Scanner;
import java.math.BigInteger;

public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        int n = scanner.nextInt();
        BigInteger ans = BigInteger.ONE;
        for (int i = 1; i <= n; i ++) {
            ans = ans.multiply(BigInteger.valueOf(i));
        }
        System.out.println(ans);
        scanner.close();
    }
}