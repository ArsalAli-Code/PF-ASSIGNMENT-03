  // why recursion is suitable for such incremental calculations ?

    /*Recursion works really well for calculations that happen step by step, like loan repayments.
    Each year can be thought of as its own little calculation, handled by a separate function call,
    which naturally keeps track of the remaining loan. Each function call knows the loan state, so 
    you don't need additional loops or variables to recall previous years.  The calculation stops
    automatically when the loan is paid off or the time runs out, and for each year, the interest
    and installment are applied in order.Recursion is straightforward, understandable, and easy to 
    follow because it reflects how things change over time.*/

#include <stdio.h>

double calculateRepayment(double loan, double rate, int years, int currentYear)
{
    if (loan <= 0 || years == 0)
        return 0;

    double interest = loan * rate;
    double installment = loan / years;
    double newLoan = loan + interest - installment;

    printf("Year %d: Remaining loan = %.2f\n", currentYear, newLoan);

    return installment + interest + calculateRepayment(newLoan, rate, years - 1, currentYear + 1);
}

int main()
{
    double loan;
    double rate;
    int years;

    printf("Enter loan amount: ");
    scanf("%lf", &loan);

    printf("Enter yearly interest rate (e.g. 0.05): ");
    scanf("%lf", &rate);

    printf("Enter number of years: ");
    scanf("%d", &years);

    double total = calculateRepayment(loan, rate, years, 1);

    printf("Total repayment = %.2f\n", total);

    return 0;
}