#include <stdio.h>
#include <math.h>

double calculateRepayment(double loan, double interestRate, int years, double installment, double extra, int year)
{
    if (loan <= 0.00001 || years <= 0) return 0.0;
    loan = loan + loan * (interestRate / 100.0);
    double payment = installment + extra;
    if (payment > loan) payment = loan;
    loan = loan - payment;
    printf("Year %d: Remaining loan = %.2f\n", year, loan);
    return payment + calculateRepayment(loan, interestRate, years - 1, installment, extra, year + 1);
}

double annuityPayment(double principal, double ratePercent, int n)
{
    if (n <= 0) return principal;
    double r = ratePercent / 100.0;
    if (r == 0.0) return principal / n;
    double denom = 1.0 - pow(1.0 + r, -n);
    return principal * r / denom;
}

int main()
{
    double loan = 100000.0;
    double interest = 5.0;
    int years = 3;
    double extra = 0.0;

    double installment = annuityPayment(loan, interest, years);

    printf("Loan = %.2f, Interest = %.2f%%, Years = %d\n", loan, interest, years);
    printf("Calculated annual installment to fully repay in %d years = %.2f\n\n", years, installment);

    printf("Repayment schedule:\n");
    double total = calculateRepayment(loan, interest, years, installment, extra, 1);
    printf("\nTotal repaid over %d years = %.2f\n\n", years, total);

    printf("Now show schedule with an extra yearly payment of 2000:\n\n");
    double totalWithExtra = calculateRepayment(100000.0, interest, years, installment, 2000.0, 1);
    printf("\nTotal repaid with extra 2000 yearly = %.2f\n", totalWithExtra);

    return 0;
}
