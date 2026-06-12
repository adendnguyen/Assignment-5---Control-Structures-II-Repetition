// ============================================================
// Name    : Adem Nguyen
// Course  : COSC 1437 — Programming Fundamentals II
// Date    : 06/12/26
// Program : Chapter 5 Major Project
// Option  : Loan Amortization Calculator
// Purpose : Calculates a loan repayment schedule based on
//           loan amount, interest rate, and monthly payments
// ============================================================

/* ----------  SECTION: PSUEDOCODE DESIGN BLOCK  ----------

DO
    get loanAmount
WHILE (loanAmount <= 0)

DO
    get annualRate
WHILE (annualRate <= 0)

DO
    get monthlyPayment
WHILE (monthlyPayment <= 0)

firstMonthInterest =
    loanAmount * (annualRate / 12 / 100)

IF monthlyPayment <= firstMonthInterest
    display warning message
    terminate program
END IF

// ===== FLAG-CONTROLLED LOOP =====
// Used because we do not know how many months it
// will take until principal exceeds interest.

isFound = false
testBalance = loanAmount
testMonth = 1

WHILE isFound is false

    interest =
        testBalance * (annualRate / 12 / 100)

    principal =
        monthlyPayment - interest

    IF principal > interest
        isFound = true
        display congratulatory message
        BREAK
    END IF

    testBalance = testBalance - principal
    testMonth++

END WHILE

// ===== COUNTER-CONTROLLED LOOP =====
// Used because exactly 5 column headings are printed.

column = 0

WHILE column < 5

    SWITCH(column)

        case 0:
            print Month

        case 1:
            print Beginning Balance

        case 2:
            print Interest Paid

        case 3:
            print Principal Paid

        case 4:
            print Ending Balance

    END SWITCH

    column++

END WHILE

// ===== CORE AMORTIZATION LOOP =====

balance = loanAmount
totalInterestPaid = 0
month = 1
continueDisplay = true
rowsShown = 0

WHILE balance > 0 AND continueDisplay = true

    // FOR LOOP
    // Used because at most 12 rows are displayed
    // before asking the user whether to continue.

    FOR row = 0 TO 11
        AND balance > 0

        beginningBalance = balance

        monthlyInterest =
            balance * (annualRate / 12 / 100)

        principalPayment =
            monthlyPayment - monthlyInterest

        IF balance <
           monthlyPayment + monthlyInterest

            principalPayment = balance

            monthlyPayment =
                principalPayment +
                monthlyInterest

        END IF

        balance =
            balance - principalPayment

        IF balance < 0
            balance = 0
        END IF

        totalInterestPaid =
            totalInterestPaid +
            monthlyInterest

        //  CONTINUE DEMONSTRATION

        IF principalPayment rounds to 0

            month++
            CONTINUE

        END IF

        print month
        print beginningBalance
        print monthlyInterest
        print principalPayment
        print balance

        //  NESTED LOOP
        // Progress bar

        percentRepaid =
            (loanAmount - balance) / loanAmount

        filled = percentRepaid * 20

        print "["

        FOR i = 0 TO 19

            IF i < filled
                print "#"
            ELSE
                print "-"
            END IF

        END FOR

        print "]"

        rowsShown++

        //  SENTINEL-CONTROLLED LOOP

        IF rowsShown = 12
           AND balance > 0

            get choice

            WHILE choice is not
                  Y, y, N, or n

                get choice

            END WHILE

            IF choice = N
               OR choice = n

                continueDisplay = false

            END IF

            rowsShown = 0

        END IF

        month++

    END FOR

END WHILE

// ===== DO-WHILE VALIDATION =====

DO
    ask user if another scenario
    should be run
WHILE response is not
      Y, y, N, or n

IF response = Y OR y
    display restart message
ELSE
    display farewell message
END IF

END PROGRAM

*/

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    const int MONTHS_PER_YEAR = 12;
    const int MAX_DISPLAY_ROWS = 12;
    const int PROGRESS_BAR_WIDTH = 20;
    const double PERCENT_DIVISOR = 100.0;
    const int HEADER_COLUMNS = 5;
    const int COLUMN_WIDTH = 20;

    double loanAmount, annualRate, monthlyPayment;

    // ===== SECTION: INPUT VALIDATION =====
    do
    {
        cout << "Enter a loan amount >> ";
        cin >> loanAmount;
    } while (loanAmount <= 0);

    do
    {
        cout << "Enter annual interest rate (%) >> ";
        cin >> annualRate;
    } while (annualRate <= 0);

    do
    {
        cout << "Enter monthly payment >> ";
        cin >> monthlyPayment;
    } while (monthlyPayment <= 0);

    double firstMonthInterest = loanAmount * (annualRate / MONTHS_PER_YEAR / PERCENT_DIVISOR);
    if (monthlyPayment <= firstMonthInterest)
    {
        cout << endl
             << " WARNING: Monthly payment is less than first month's interest" << endl;
        return 1;
    }

    // ===== SECTION: Loop Type Showcase =====
    cout << endl;
    // Flag controlled loop:
    // Used because we do not know how many months it
    // will take until principal exceeds interest.
    bool isFound = false;
    double testBalance = loanAmount;
    int testMonth = 1;

    while (!isFound)
    {
        double interest = testBalance * (annualRate / MONTHS_PER_YEAR / PERCENT_DIVISOR);
        double principal = monthlyPayment - interest;
        if (principal > interest)
        {
            isFound = true;

            cout << "Congrats!" << endl;
            cout << "Principal exceeds interest beginning in month " << testMonth << endl;
            break; // BREAK DEMONSTRATION
        }
        testBalance -= principal;
        testMonth++;
    }

    // Counter controlled loop:
    // Used because exactly 5 column headings are printed.
    int column = 0;
    while (column < HEADER_COLUMNS)
    {
        cout << fixed << setprecision(2);
        switch (column)
        {
        case 0:
            cout << right << setw(8) << ("Month");
            break;
        case 1:
            cout << setw(COLUMN_WIDTH) << ("Beginning Balance");
            break;
        case 2:
            cout << setw(COLUMN_WIDTH) << ("Interest Paid");
            break;
        case 3:
            cout << setw(COLUMN_WIDTH) << ("Principal Paid");
            break;
        case 4:
            cout << setw(COLUMN_WIDTH) << ("Ending Balance") << endl;
            break;
        }
        column++;
    }

    // ===== SECTION: Core Amortization Loop =====
    double balance = loanAmount;
    double totalInterestPaid = 0.0;
    int month = 1;
    bool contineDisplay = true;
    int rowsShown = 0;

    while (balance > 0 && contineDisplay)
    {
        // FOR LOOP (DISPLAY WINDOW)
        // Used because at most 12 rows are displayed
        // before asking the user whether to continue.
        for (int row = 0; row < MAX_DISPLAY_ROWS && balance > 0; row++)
        {
            double beginningBalance = balance;

            double monthlyInterest = balance * (annualRate / MONTHS_PER_YEAR / PERCENT_DIVISOR);

            double principalPayment = monthlyPayment - monthlyInterest;

            if (balance < monthlyPayment + monthlyInterest)
            {
                principalPayment = balance;
                monthlyPayment = principalPayment + monthlyInterest;
            }

            balance -= principalPayment;
            if (balance < 0)
            {
                balance = 0;
            }
            totalInterestPaid += monthlyInterest;

            if (contineDisplay)
            {
                // CONTINUE DEMONSTRATION
                if (round(principalPayment * 100.0) / 100.0 == 0)
                {
                    month++;
                    continue;
                }

                cout << right
                     << setw(8) << month
                     << setw(COLUMN_WIDTH) << beginningBalance
                     << setw(COLUMN_WIDTH) << monthlyInterest
                     << setw(COLUMN_WIDTH) << principalPayment
                     << setw(COLUMN_WIDTH) << balance
                     << endl;

                // NESTED LOOP / PROGRESS BAR
                double percentRepaid = ((loanAmount - balance) / loanAmount);
                int filled = percentRepaid * PROGRESS_BAR_WIDTH;
                cout << "Progress: [";
                for (int i = 0; i < PROGRESS_BAR_WIDTH; i++)
                {
                    if (i < filled)
                    {
                        cout << "#";
                    }
                    else
                    {
                        cout << "-";
                    }
                }
                cout << "] "
                     << percentRepaid * 100.0
                     << "%" << endl;

                rowsShown++;

                if (rowsShown == MAX_DISPLAY_ROWS && balance > 0)
                {
                    char choice;
                    cout << endl
                         << "Display the next 12 months? (Y/N) >> ";
                    cin >> choice;

                    // SENTINEL CONTROL LOOP
                    // This is used because I want to continue asking for a
                    // choice until the user either enters Y, y, N, or N
                    while (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')
                    {
                        cout << endl
                             << "Display the next 12 months? (Y/N) >> ";
                        cin >> choice;
                    }

                    if (choice == 'N' || choice == 'n')
                    {
                        contineDisplay = false;
                    }
                    rowsShown = 0;
                }
            }

            month++;
        }
    }
    // ===== SECTION: Do While Input Validation =====
    char restartChoice;
    do
    {
        cout << endl
             << "Run another scenario> (Y/N) >> ";
        cin >> restartChoice;
    } while (restartChoice != 'Y' && restartChoice != 'y' && restartChoice != 'N' && restartChoice != 'n');

    if (restartChoice == 'Y' || restartChoice == 'y')
    {
        cout << endl
             << "Program would restart with new values" << endl;
    }
    else
    {
        cout << endl
             << "Thank you for using the Loan Amortization Calculator" << endl;
    }

    return 0;

    /*
    =========================================
    BUG AVOIDANCE LOG
    =========================================

    1.Off-by-One Error
        Risk: The progress bar loop could print 19 or 21 characyters.

        Prevention: The loop uses i=0 and i<PROGRESS_BAR_WIDTH (20) which
        executes exactly 20 times

    2.Infinite Loop Prevention
        Risk:The counter control loop could run forever

        Prevention: Increment the counter by one for each iteration

    3.Division by Zero
        Risk:Percent repaid calculation divides by loan amount

        Prevention: Loan amount is validated using a do...while loop and
        must be greater than zero before calculations begin.

    4.Software Patches
        Risk: I was tempted to force the final balance to zero with extra corrections
        if balance < monthlyPayment + monthlyInterest

        Root Cause:
        Final payment logic was not handled correctly

        Proper Fix:
        Detect final payment month and adjust principal payment before updating balance

    5.Semicolon After Loop Header
        Risk: while(balance > 0); would create an empty infinite loop and prevents the
        amortization logic from executing

        Prevention: Carefully checked loop headers to ensure no semicolons.
    */
}

/*Test Run #1
    Enter a loan amount >> 5000
    Enter annual interest rate (%) >> 6
    Enter monthly payment >> 300

    Congrats!
    Principal exceeds interest beginning in month 1
    Month   Beginning Balance       Interest Paid      Principal Paid      Ending Balance
        1             5000.00               25.00              275.00             4725.00
    Progress: [#-------------------] 5.50%
        2             4725.00               23.62              276.38             4448.62
    Progress: [##------------------] 11.03%
        3             4448.62               22.24              277.76             4170.87
    Progress: [###-----------------] 16.58%
        4             4170.87               20.85              279.15             3891.72
    Progress: [####----------------] 22.17%
        5             3891.72               19.46              280.54             3611.18
    Progress: [#####---------------] 27.78%
        6             3611.18               18.06              281.94             3329.24
    Progress: [######--------------] 33.42%
        7             3329.24               16.65              283.35             3045.88
    Progress: [#######-------------] 39.08%
        8             3045.88               15.23              284.77             2761.11
    Progress: [########------------] 44.78%
        9             2761.11               13.81              286.19             2474.92
    Progress: [##########----------] 50.50%
        10             2474.92               12.37              287.63             2187.29
    Progress: [###########---------] 56.25%
        11             2187.29               10.94              289.06             1898.23
    Progress: [############--------] 62.04%
        12             1898.23                9.49              290.51             1607.72
    Progress: [#############-------] 67.85%

    Display the next 12 months? (Y/N) >> y
        13             1607.72                8.04              291.96             1315.76
    Progress: [##############------] 73.68%
        14             1315.76                6.58              293.42             1022.34
    Progress: [###############-----] 79.55%
        15             1022.34                5.11              294.89              727.45
    Progress: [#################---] 85.45%
        16              727.45                3.64              296.36              431.09
    Progress: [##################--] 91.38%
        17              431.09                2.16              297.84              133.24
    Progress: [###################-] 97.34%
        18              133.24                0.67              133.24                0.00
    Progress: [####################] 100.00%

    Run another scenario> (Y/N) >> y

    Program would restart with new values
*/

/*Test Run #2
    Enter a loan amount >> 10000
    Enter annual interest rate (%) >> 10.5
    Enter monthly payment >> 650

    Congrats!
    Principal exceeds interest beginning in month 1
    Month   Beginning Balance       Interest Paid      Principal Paid      Ending Balance
        1            10000.00               87.50              562.50             9437.50
    Progress: [#-------------------] 5.62%
        2             9437.50               82.58              567.42             8870.08
    Progress: [##------------------] 11.30%
        3             8870.08               77.61              572.39             8297.69
    Progress: [###-----------------] 17.02%
        4             8297.69               72.60              577.40             7720.30
    Progress: [####----------------] 22.80%
        5             7720.30               67.55              582.45             7137.85
    Progress: [#####---------------] 28.62%
        6             7137.85               62.46              587.54             6550.30
    Progress: [######--------------] 34.50%
        7             6550.30               57.32              592.68             5957.62
    Progress: [########------------] 40.42%
        8             5957.62               52.13              597.87             5359.75
    Progress: [#########-----------] 46.40%
        9             5359.75               46.90              603.10             4756.65
    Progress: [##########----------] 52.43%
        10             4756.65               41.62              608.38             4148.27
    Progress: [###########---------] 58.52%
        11             4148.27               36.30              613.70             3534.57
    Progress: [############--------] 64.65%
        12             3534.57               30.93              619.07             2915.49
    Progress: [##############------] 70.85%

    Display the next 12 months? (Y/N) >> y
        13             2915.49               25.51              624.49             2291.00
    Progress: [###############-----] 77.09%
        14             2291.00               20.05              629.95             1661.05
    Progress: [################----] 83.39%
        15             1661.05               14.53              635.47             1025.58
    Progress: [#################---] 89.74%
        16             1025.58                8.97              641.03              384.56
    Progress: [###################-] 96.15%
        17              384.56                3.36              384.56                0.00
    Progress: [####################] 100.00%

    Run another scenario> (Y/N) >> n

    Thank you for using the Loan Amortization Calculator    
*/
