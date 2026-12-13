#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cfloat>
#include <string>
#include <map>
#include <vector>
#include <set>

using namespace std;
string arith_expr; // expression on which the game is played, can be random or given by the user
char play_option;  // playing as minimizer(m), maximizer(M) or neither(d).
int num_ops; // to count number of operations in expression
string randomExpr(int);
int parenthesize (string&, int, int, int);
bool test_instantiated (const string &);
float evaluate (const string&, int, int);
float play_min_max (string, char option);
int max_min (string&);
char min_max(string&, int, float&);
float play_min_max_i (string);
void create_var_list(const string&, map<char, vector<int> >&);
inline void substitute (string& expr, const vector<int>& vec, char c);
void remove_whitespaces(string&);

bool divide_by_zero = false;
const float myflt_max = 100000;
map<char, vector<int> > varlist;	// the list of variables and their positions


main(int argc, char* argv[])
{
    srand(time(NULL));
    int num_var;
         
    if (((argc==3)&&(!isdigit(argv[2][0]))) || ((argc==2)&&(argv[1][0]!='-')))
    //((argc==2)&&(argv[1][0]!='-))' //If the 2nd or 3rd parameter is the expression given by the user
    {
        arith_expr = argv[2];	// note: no error checking done...
        play_option = argv[1][1];
    }
    else
    {
         if ((argc==3)&&(isdigit(argv[2][0])))//||((argc==2)&&(isdigit(argv[1][0])))
         // If 3rd parameter is a digit to specify number of variables to be present in the random expression
         {
              num_var = atoi(argv[2]);
              play_option = argv[1][1];
              arith_expr = randomExpr( num_var);
              cout   << "Generating a random expression with " << num_var << " variables" << endl;
         }
         if (argc<3)
         {
              num_var = rand()%26;
              arith_expr = randomExpr(num_var);
              if ((argc==2) && (isalpha(argv[1][1])))
              play_option=argv[1][1];
              else play_option= 'd';
             //Print usage if arithmetic expression or the number of variables in the expression are not provided
              cout << "Usage: " << argv[0] << " -[d|m|M] [(fully parenthesized) arithmetic expression OR number of variables]" << endl
              << "-d, Play min-max game and show the optimal solution. This is the default option." << endl
              << "-m, User is the minimizer while computer is the maximizer" << endl
              << "-M, User is the maximizer while computer is the minimizer" << endl
              << "Example:" << endl 
              << argv[0] << " -M \"((A+1)-B)/(A*C)\"" << endl 
              << "OR "
              << argv[0] << " -M 3" << endl 
              << "Generating a random expression with 3 variables" << endl;
          }
    }
    // randomly parenthesize the expression with numops operators
    parenthesize (arith_expr, 0, arith_expr.size()-1, num_ops);
//    play_option = 'd';		// default value.
//    if (argc == 2)
//      play_option = argv[1][1];
//  } 
  cout << arith_expr << endl;

  // first remove whitespaces  
  remove_whitespaces(arith_expr);	
  // create the variable list map for the arithmetic expression and play min-max game.
  create_var_list(arith_expr, varlist);
  cout << "varlist size = " << varlist.size() << endl;

  
  //if (argv[1][1] == 'd')
  float answer = play_min_max(arith_expr, play_option);
  cout << "Min-Max value of " << arith_expr << " = " << answer << endl;
 
  create_var_list(arith_expr, varlist);	//recreate varlist. TODO: check why this varlist expands otherwise.
  // If the game play was in 'm' or 'M' mode, play again on same expression to see who's the winner.
  float answer1;
  char yn;
  
  if (play_option == 'm') {
    cout << "My score is " << answer << ". Would you like to determine your score (Y/N)?" << endl;
    cin >> yn;
    if (tolower(yn) == 'n') {
      cout << "Bye." << endl;
      return 0;
    }
    cout << "Playing Min-Max on " << arith_expr << "...." << endl;
    answer1 = play_min_max(arith_expr, 'M');
    cout << "Your score is " << answer1 << endl; 
    if (answer > answer1)
      cout << "My score is larger. I win!" << endl;
    if (answer == answer1)
      cout << "Our scores are equal. It's a tie." << endl;
    if (answer < answer1)
      cout << "Your score is larger. You win!" << endl;
  }

  if (play_option == 'M') {
    cout << "Your score is " << answer << ". Would you like to determine my score (Y/N)?" << endl;
    cin >> yn;
    if (tolower(yn) == 'n') {
      cout << "Bye." << endl;
      return 0;
    }
    cout << "Playing Min-Max on " << arith_expr << "...." << endl;
    answer1 = play_min_max(arith_expr, 'm');
    cout << "My score is " << answer1 << endl; 
    if (answer1 > answer)
      cout << "My score is larger. I win!" << endl;
    if (answer == answer1)
      cout << "Our scores are equal. It's a tie." << endl;
    if (answer1 < answer)
      cout << "Your score is larger. You win!" << endl;
  }

}

string randomExpr(int num_var)
{
    int dig_or_var; // to select a digit or variable in 1:3 ratio
    int rand_op; // to select a random operation
    int rand_alpha; // to select random aplhabet
    int rand_digit; // to select random digit
    string digit = "123456789"; //string of constant to select digits
    string alpha=""; //string of alphabet to select variables
    string symbols = "+-*/"; //string of symbols to select operators
    set<char> alpha_rem; // set of remaining aphabets
    arith_expr ="";
    num_ops=0; //initialise number of operators in expression
    for (int i=0; i<num_var; ++i)
    {
        alpha_rem.insert('A'+i); //initialise the variable set to contain first 'num_var' alphabets
        alpha += 'A'+i;
    }
    while (!alpha_rem.empty())
    {
        dig_or_var = rand()%4;// to select a digit or variable in 1:3 ratio
        if (dig_or_var<3) //add alphabet as a variable. with probability 3/4
        {
            rand_alpha = rand()%num_var;
            arith_expr += alpha[rand_alpha];
            //if (alpha_rem.find(alpha[rand_alpha])) //find and remove used variable from set
            alpha_rem.erase(alpha_rem.erase(alpha[rand_alpha]));
        }
        else
        {
            rand_digit = rand()%9; // OR add digit as a constant. with probability 1/4
            arith_expr += digit[rand_digit];
        }
        rand_op = rand()%4;
        arith_expr += symbols[rand_op]; //add arithmetic oprator
        num_ops++;
     }
     arith_expr.erase(arith_expr.size()-1,1); // remove the extra operator added in the end
     num_ops--;
     return arith_expr;
}
// remove whitespaces from the string.
void remove_whitespaces(string& expr) {
  for (int i=0; i < expr.size();)
    if (isspace(expr[i]))
      expr.erase(i,1);
    else
      ++i;
}

int parenthesize (string& expr, int left, int right, int count)
{
      int position, j; 
    
      //boundary condition.
      if (count <= 1)
        return right;
      int split = rand()%count + 1;  // parenthesize here.
    
      // find the position in string to parenthesize
      for (position=left, j= 0; j < split;) {
        if (!isalnum(expr[++position]))
          ++j;
      }
    
      // Parenthesize left operand.
      int new_l = position;
      if (split > 1) {
        expr.insert(position, 1, ')');
        expr.insert(left++, 1, '(');
        new_l = parenthesize (expr, left, position, split-1);
        new_l += 2;
      }
      //cout << expr << endl;
    
      // Parenthesize right operand.
      int new_r = new_l + right - position;
      if (count - split > 0) {
        expr.insert(new_l+1, 1, '(');
        expr.insert(new_l+2+right-position, 1, ')');
        new_r = parenthesize (expr, new_l+2, new_l+1+right-position, count-split);
        new_r += 1;
      }
      return new_r;
}
// Create the variable list map for the arithmetic expression
//In the map, the key elements are the expression variables and value is the postions in which the variable occurs
void create_var_list(const string& expr, map<char, vector<int> >& varlist) {
  varlist.clear();
  for (int i=0; i < expr.size(); ++i) {
    if (isalpha(expr[i]))
      varlist[expr[i]].push_back(i);
  }
  return;
}


// Return true if the given arithmetic expression has no variables (i.e. is fully instantiated).
// Return false otherwise.
bool test_instantiated (const string& expr, int left, int right) {
  for (int i = left; i <= right; ++i) {
    if (isalpha(expr[i]))
      return false;
  }
  return true;
}

// Evaluate the fully instantiated arithmetic expression (from position left to
// right) and return its value.
// No checking to see if it's fully instantiated.
float evaluate (const string& expr, int left, int right) {
  // test if divide_by_zero is set
  if (divide_by_zero == true)
    return myflt_max;

  // If parenthesis at left and right position match, discard them.
  if (expr[left] == '(') {
    int i = left+1, count = 1;
    while (count > 0 && i <= right) {
      if (expr[i] == '(')
        ++count;
      if (expr[i] == ')')
        --count;
      ++i;
    }
    if (count == 0 && i-1 == right)
      return evaluate (expr, left+1, right-1);
  }

  int sum = 0, brack = 0;
  for (int i = left; i <= right; ++i) {
    if (expr[i] == '(')
      ++brack;  
    if (expr[i] == ')')
      --brack; 
    if (expr[i] == '+' && brack == 0)
      return (evaluate(expr,left, i-1) + evaluate(expr,i+1, right));
    if (expr[i] == '-' && brack == 0)
      return (evaluate(expr,left, i-1) - evaluate(expr,i+1, right));
    if (expr[i] == '*' && brack == 0)
      return (evaluate(expr,left, i-1) * evaluate(expr,i+1, right));
    if (expr[i] == '/' && brack == 0) {
      float denom = evaluate(expr,i+1, right);
      if (denom == 0 && test_instantiated(expr, i+1,right) == true) {	// test for 'divide by zero'
        divide_by_zero = true;
        return myflt_max;
      }
      return (evaluate(expr,left, i-1)/denom);
    }
    if (isdigit(expr[i]))
      sum = sum*10 + expr[i] - '0';
    //if (isalpha(expr[i]))		// so the answer may not make sense if expression has variables.
      //sum = sum*10 + expr[i];
  }
  //cout << left << " right = " << right << " sum = " << sum << endl;
  return sum;
}



// Play the min-max game on the expr as a minimizer or maximizer or both
// and return the optimal value.
float play_min_max (string expr, char play_option) {

  int no_var = varlist.size();	//Count # variables in expr.

/*
  cout << "no_vars = " << no_var << endl;
  map<char, vector<int> >::iterator it;
  for (it = varlist.begin(); it != varlist.end(); ++it)
    cout << it->first << ", " << (it->second).size() << endl;
*/
  // Substitute variables one by one and evaluate the final expression.
  for (int i=0; i < no_var; ++i) {
    float val;
    int j;
    char ch2;

    if (play_option == 'M') {		// user is the maximizer
      do {
        cout << "Enter a digit 0--9." << endl;
        cin >> j;					// note: no input validation
        ch2 = min_max(expr, j, val);
        if (divide_by_zero == true)
          cout << "Invalid entry. Reenter" << endl;
      } while (divide_by_zero == true);
      substitute(expr, varlist[ch2], '0'+ j);	// update expression
    }

    if (play_option == 'm') {		// user is the minimizer
      string expr1 = expr;
      j = max_min (expr1); 	// Find the number to substitute and update the expression.
      cout << "I choose " << j << ". Enter the variable to substitute this and press <return>." << endl;
      do {
        cin >> ch2;
        substitute(expr, varlist[ch2], '0'+j);	// update expression
        divide_by_zero = false;
        evaluate(expr,0, expr.size()-1);
        if (divide_by_zero == true) {
          cout << "Invalid variable. Reenter" << endl;
          substitute(expr, varlist[ch2], ch2);	// reset expression
        }
      } while (divide_by_zero == true);
    }
    if (play_option == 'd')
      j = max_min (expr); 	// Find the number to substitute and update the expression.

    cout << j << " -> " << expr << endl;
  }
  divide_by_zero = false;
  float answer = evaluate (expr, 0, expr.size()-1);
  // cout << "Answer = " << answer << endl;
  return answer;
}
// Maximizer: Find next value to substitute in expression. Modify the expression
// accordingly and return the value substituted. A return of -1 implies an inability to substitute.
int max_min (string& expr) {
  float current_max = -FLT_MAX;	// current maximum.
  int ret_val = -1;	// value returned.
  char ch1, ch2;

  for (int i = 0; i < 10; ++i) {
    float val=0;
    // cout << "max_min: expr = " << expr << endl;
    ch1 = min_max(expr, i, val);	// substitute with i.
    //cout << "max_min: substitute variable " << ch1 << " with value = " << i << " min value = " << val << endl;
    if (val > current_max && divide_by_zero == false) {			// is this is a better choice?
      current_max = val;
      ch2 = ch1;
      ret_val = i;
    }
  }

  // update expression
  substitute(expr, varlist[ch2], '0'+ret_val);

  //cout << "  max_min: final expr: " << expr << " with value = " << current_max << " return val = " << ret_val << endl;
  return ret_val;
}


// Minimizer: For the given value, find (and return) the variable to substitute and return
// the optimal value with this substitution.
char min_max(string& expr, int val, float& optimal) {
  string expr1 = expr;
  float current_min = myflt_max;	// current min.
  char retc = 0;
  map<char, vector<int> >::iterator it;
//
  for (it = varlist.begin(); it!= varlist.end(); ++it) {
    if (expr.find(it->first) == string::npos) //???
      continue;
    // try substituting here and play.
    substitute (expr, it->second, '0' + val);

    //cout << "min_max: expr = " << expr << " it->first = " << it->first << (it->second)[0] << endl;
    // cout << "min_max_erase: expr = " << expr << " temp.first = " << temp.first << (temp.second)[0] << endl;
    float ans = play_min_max_i (expr);

    if (ans < current_min && divide_by_zero == false) {	// is this a better position?
      current_min = ans;
      retc = it->first;
    }
    substitute (expr, it->second, it->first);	// reset the expression
    // cout << "min_max: expr = " << expr << " temp.first = " << temp.first << (temp.second)[0] << endl;
  }

  // return the instantiated expression
  if (current_min != myflt_max) {
    divide_by_zero = false;
  }
  optimal = current_min;
  // cout << "min_max: char = " << retc << " opt. value = " << optimal << endl;
  return retc;
}

// Substitute the string with char c at positions given by vec.
inline void substitute (string& expr, const vector<int>& vec, char c) {
  for (int i=0; i < vec.size(); ++i)
    expr[vec[i]] = c;
}



// Play the min-max game on the expr and return the optimal value.
// Same as original except that it has no comments and called by maxmin and minmax after the first time.
float play_min_max_i (string expr) {
  //Count # variables in expr.
  int no_var = 0;
  set<char> S;
  for (int i=0; i < expr.size(); ++i) {
    if (isalpha(expr[i]))
      S.insert(expr[i]);
  }
  no_var = S.size();

  //cout << "min_max_i: no_vars " << no_var << endl;
  // Substitute variables one by one and evaluate the final expression.
  for (int i=0; i < no_var; ++i) {
    int j = max_min (expr); 	// Find the number to substitute.
    if (j == -1) { 		// unable to substitute? End condition
      divide_by_zero = true;
      return myflt_max;
    }
  }
  divide_by_zero = false;
  return (evaluate (expr, 0, expr.size()-1));
}


