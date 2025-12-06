#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAXE 118 

/* Periodic table elements */
const char *elements[MAXE] = {
    "H","He","Li","Be","B","C","N","O","F","Ne","Na","Mg","Al","Si","P","S","Cl","Ar","K","Ca",
    "Sc","Ti","V","Cr","Mn","Fe","Co","Ni","Cu","Zn","Ga","Ge","As","Se","Br","Kr","Rb","Sr","Y","Zr",
    "Nb","Mo","Tc","Ru","Rh","Pd","Ag","Cd","In","Sn","Sb","Te","I","Xe","Cs","Ba","La","Ce","Pr","Nd",
    "Pm","Sm","Eu","Gd","Tb","Dy","Ho","Er","Tm","Yb","Lu","Hf","Ta","W","Re","Os","Ir","Pt","Au","Hg",
    "Tl","Pb","Bi","Po","At","Rn","Fr","Ra","Ac","Th","Pa","U","Np","Pu","Am","Cm","Bk","Cf","Es","Fm",
    "Md","No","Lr","Rf","Db","Sg","Bh","Hs","Mt","Ds","Rg","Cn","Nh","Fl","Mc","Lv","Ts","Og"
};

/* ===== Helper Functions for Chemistry ===== */
int isValidElement(const char *sym) {
    for (int i = 0; i < MAXE; i++)
        if (strcmp(sym, elements[i]) == 0) return 1;
    return 0;
}

int indexOfElement(const char *sym) {
    for (int i = 0; i < MAXE; i++)
        if (strcmp(sym, elements[i]) == 0) return i;
    return -1;
}
    
int igcd(int a, int b) { while (b) { int t=a%b; a=b; b=t; } return a; }
int gcd4(int a,int b,int c,int d){
    int g=0; if(a)g=igcd(g?g:a,a); if(b)g=igcd(g?g:b,b); if(c)g=igcd(g?g:c,c); if(d)g=igcd(g?g:d,d);
    return g?g:1;
}

void stripLeadingCoef(const char *in,char *out,int *coef){
    int i=0,n=0;
    while(isdigit((unsigned char)in[i])){ n=n*10+(in[i]-'0'); i++; }
    *coef=(n==0)?1:n;
    strcpy(out,in+i);
}

int countAtomsFormula(const char *formula,int *counts,int coef){
    int len=strlen(formula);
    for(int i=0;i<len;){
        if(isupper((unsigned char)formula[i])){
            char sym[3]={0,0,0};
            sym[0]=formula[i]; i++;
            if(i<len && islower((unsigned char)formula[i])){ sym[1]=formula[i]; i++; }
            if(!isValidElement(sym)){ printf("Invalid element: %s\n",sym); return 0; }
            int num=0; while(i<len && isdigit((unsigned char)formula[i])){ num=num*10+(formula[i]-'0'); i++; }
            if(num==0) num=1;
            int idx=indexOfElement(sym); counts[idx]+=coef*num;
        } else i++;
    }
    return 1;
}

int sumSide(const char *f1,int c1,const char *f2,int c2,int *acc){
    if(f1[0]){ if(!countAtomsFormula(f1,acc,c1)) return 0; }
    if(f2[0]){ if(!countAtomsFormula(f2,acc,c2)) return 0; }
    return 1;
}

int isBalancedEff(const char *r1,const char *r2,const char *p1,const char *p2,
                  int e1,int e2,int e3,int e4){
    int L[MAXE]={0},R[MAXE]={0};
    if(!sumSide(r1,e1,r2,e2,L))return 0;
    if(!sumSide(p1,e3,p2,e4,R))return 0;
    for(int i=0;i<MAXE;i++) if(L[i]!=R[i]) return 0;
    return 1;
}

void printTerm(int coef,const char *formula,int *first){
    if(!formula[0])return;
    if(!*first)printf(" + ");
    *first=0;
    if(coef==1) printf("%s",formula); else printf("%d%s",coef,formula);
}

/* ===== Arithmetic Calculator ===== */
void arithmeticCalculator() {
    double numbers[MAX_TOKENS];
    char operators[MAX_TOKENS];
    int numIndex = 0, opIndex = 0;

    printf("\nEnter a full expression (example: 10 + 5 * 2 - 4 / 1 =):\n");

    while (1) {
        char token[100];
        scanf("%s", token);
        if (strcmp(token, "=") == 0) break;
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
            operators[opIndex++] = token[0];
        } else {
            numbers[numIndex++] = atof(token);
        }
    }

    for (int i = 0; i < opIndex; i++) {
        if (operators[i] == '*' || operators[i] == '/') {
            if (operators[i] == '*') numbers[i] = numbers[i] * numbers[i + 1];
            else {
                if (numbers[i + 1] == 0) { printf("Error: Division by zero.\n"); return; }
                numbers[i] = numbers[i] / numbers[i + 1];
            }
            for (int j = i + 1; j < numIndex - 1; j++) numbers[j] = numbers[j + 1];
            for (int j = i; j < opIndex - 1; j++) operators[j] = operators[j + 1];
            numIndex--; opIndex--; i--;
        }
    }

    double result = numbers[0];
    for (int i = 0; i < opIndex; i++) {
        if (operators[i] == '+') result += numbers[i + 1];
        else if (operators[i] == '-') result -= numbers[i + 1];
    }

    printf("Result: %.2lf\n", result);
}
/* ===== Chemical Equation Balancer ===== */
void chemicalBalancer() {
    while(1){
        int choice;
        char in_r1[64]="",in_r2[64]="",in_p1[64]="",in_p2[64]="";
        char r1[64]="",r2[64]="",p1[64]="",p2[64]="";
        int b1=1,b2=1,b3=1,b4=1;

        printf("\nChoose reaction type:\n");
        printf("1) Combination (A + B -> AB)\n");
        printf("2) Decomposition (AB -> A + B)\n");
        printf("3) Single Displacement (A + BC -> AC + B)\n");
        printf("4) Double Displacement (AB + CD -> AD + CB)\n");
        printf("5) Combustion (Hydrocarbon + O2 -> CO2 + H2O)\n");
        printf("6) Back to Main Menu\n");
        printf("Enter choice: ");
        if(scanf("%d",&choice)!=1) return;

        if(choice==6) break;

        if(choice==1){ printf("Enter reactant 1: "); scanf("%63s",in_r1);
                       printf("Enter reactant 2: "); scanf("%63s",in_r2);
                       printf("Enter product: "); scanf("%63s",in_p1); }
        else if(choice==2){ printf("Enter reactant: "); scanf("%63s",in_r1);
                            printf("Enter product 1: "); scanf("%63s",in_p1);
                            printf("Enter product 2: "); scanf("%63s",in_p2); }
        else if(choice==3){ printf("Enter element A: "); scanf("%63s",in_r1);
                            printf("Enter compound BC: "); scanf("%63s",in_r2);
                            printf("Enter product AC: "); scanf("%63s",in_p1);
                            printf("Enter product B: "); scanf("%63s",in_p2); }
        else if(choice==4){ printf("Enter AB: "); scanf("%63s",in_r1);
                            printf("Enter CD: "); scanf("%63s",in_r2);
                            printf("Enter AD: "); scanf("%63s",in_p1);
                            printf("Enter CB: "); scanf("%63s",in_p2); }
        else if(choice==5){ printf("Enter hydrocarbon: "); scanf("%63s",in_r1);
                            printf("Enter oxygen: "); scanf("%63s",in_r2);
                            printf("Enter CO2: "); scanf("%63s",in_p1);
                            printf("Enter H2O: "); scanf("%63s",in_p2); }
        else { printf("Invalid choice.\n"); continue; }

        stripLeadingCoef(in_r1,r1,&b1);
        stripLeadingCoef(in_r2,r2,&b2);
        stripLeadingCoef(in_p1,p1,&b3);
        stripLeadingCoef(in_p2,p2,&b4);

        int found=0;
        for(int c1=1;c1<=10;c1++){
            for(int c2=1;c2<=10;c2++){
                for(int c3=1;c3<=10;c3++){
                    for(int c4=1;c4<=10;c4++){
                        int e1 = c1*b1;
                        int e2 = c2*b2;
                        int e3 = c3*b3;
                        int e4 = c4*b4;
                        if(isBalancedEff(r1,r2,p1,p2,e1,e2,e3,e4)){
                            int g=gcd4(e1,e2,e3,e4);
                            if(g>1){ e1/=g; e2/=g; e3/=g; e4/=g; }
                            printf("\n*** Balanced Equation ***\n");
                            int first=1;
                            printTerm(e1,r1,&first);
                            printTerm(e2,r2,&first);
                            printf(" -> ");
                            first=1;
                            printTerm(e3,p1,&first);
                            printTerm(e4,p2,&first);
                            printf("\n*************************\n");
                            found=1;
                            goto done;
                        }
                    }
                }
            }
        }
        done:
        if(!found) printf("Could not balance this equation.\n");
    }
}

/* ===== College Grade Calculator (Raw Scores & Weights) ===== */
void collegeGradeCalculator() {
    int n;
    double score[50], total[50], weight[50], finalGrade = 0.0, totalWeight = 0.0;

    printf("\n--- College Grade Calculator ---\n");
    printf("Instructions:\n");
    printf("1. Enter the number of grading components (e.g., quizzes, midterms, finals).\n");
    printf("2. For each component, enter:\n");
    printf("   - Your raw score (e.g., 25)\n");
    printf("   - The total possible score (e.g., 30)\n");
    printf("   - The weight percentage (e.g., quizzes 30%%, midterm 40%%, finals 30%%)\n");
    printf("Example: If you scored 25 out of 30 in quizzes with 30%% weight, enter: 25 30 30\n\n");

    printf("Enter number of grading components: ");
    scanf("%d", &n);

    // Get scores, totals, and weights
    for (int i = 0; i < n; i++) {
        printf("Component %d (score total weight): ", i + 1);
        scanf("%lf %lf %lf", &score[i], &total[i], &weight[i]);
        weight[i] /= 100.0; // Convert percentage to decimal
    }

    // Compute weighted average
    for (int i = 0; i < n; i++) {
        double percentScore = (score[i] / total[i]) * 100;  // score as %
        finalGrade += percentScore * weight[i];
        totalWeight += weight[i];
    }

    if (totalWeight > 0) finalGrade = finalGrade / totalWeight;

    // Display result
    printf("\n*** Final Grade Result ***\n");
    printf("Your final grade: %.2lf%%\n", finalGrade);
    if (finalGrade >= 75) printf("Status: PASSED\n");
    else printf("Status: FAILED\n");
    printf("***************************\n");
}

/* ===== Main Menu ===== */
int main() {
    while(1) {
        int choice;
        printf("\n=== Main Menu ===\n");
        printf("1) Arithmetic Expression Calculator\n");
        printf("2) Chemical Equation Balancer\n");
        printf("3) College Grade Calculator\n");
        printf("4) Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1: arithmeticCalculator(); break;
            case 2: chemicalBalancer(); break;
            case 3: collegeGradeCalculator(); break;
            case 4: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice.\n"); break;
        }
    }
    return 0;
}