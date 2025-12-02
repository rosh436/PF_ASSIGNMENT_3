/*A bank wants to calculate the total repayment amount for a loan using a recursive
approach. The loan decreases each year after paying a fixed installment, and interest is applied
annually to the remaining loan. Design a recursive function calculateRepayment(loan, interestRate, years)
that prints the repayment schedule year by year in the format "Year X: Remaining loan = Y" and
calculates the total repayment for n years. Identify the base case (loan fully repaid or no years
remaining) and the recursive case (repayment for remaining years). Using this function, trace the
repayment for a loan of 100,000 at 5% yearly interest over 3 years, and explain how recursion
helps track the loan state across years. Extend the function logically to handle extra yearly
payments and discuss why recursion is suitable for such incremental calculations.*/
#include<Stdio.h>
#include<math.h>
float calculateRepayment(float loan, float interestRate, int years, float installment, float extraPayment);
int main(){
	int years=3;               //fixed installment
	float loan=100000.0,interestRate=0.05;
    float numerator = interestRate * pow(1 + interestRate, years);
    float denominator = pow(1 + interestRate, years) - 1;
    float installment = loan * (numerator / denominator);
    float extraPayment = 500.0;   //extra payment added for each year
	printf("LOAN REPAYMENT:");
	float totalRepayment = calculateRepayment(loan, interestRate, years, installment, extraPayment);

    printf("\nTotal repayment over %d years = %.2f\n", years, totalRepayment);
	return 0;
}
float calculateRepayment(float loan, float interestRate, int years, float installment, float extraPayment){

	float interest, amount, remainingLoan;
	if(years==0){
		return 0;
	}
	else if(loan<=0){
		return 0;
	}
	else{
			interest = interestRate * loan;
		    amount = interest + loan;           //amount owed before installment
            float totalPay = installment + extraPayment;     
            float remainingLoan = amount - totalPay;      // Remaining loan after paying this year's amount
		    if (remainingLoan < 0)
            remainingLoan = 0;
            int currentYear=3-years+1;
			printf("\nYear %d: Remaining loan = %.2f\n", currentYear, remainingLoan);
			printf("The total repayment in year %d is %.2f\n", currentYear, totalPay);
			float futurePayments=calculateRepayment(remainingLoan, interestRate, years-1, installment, extraPayment);
			return futurePayments + totalPay;
}
}

