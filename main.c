#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// dfa: 确定有限状态自动机
// dfa判断字符串是否表示数值
// 有效输入字符: " ", "数字", "+-", ".", "eE"

enum INPUT_TYPE 
{
  SPACE,
  DIGIT,
  SIGN,
  DOT,
  EXP,
  OTHER,
  INPUT_TYPE_COUNT,
  STATE_COUNT = 10
};

// 状态转移表
int transition[STATE_COUNT][INPUT_TYPE_COUNT] = 
{
  // 行 = 当前状态, 列 = 输入类型, 值 = 下一个状态
  // SPACE, DIGIT, SIGN, DOT, EXP, OTHER
  {  0,     2,     1,    4,   -1,  -1 }, // 0 起始空格
  { -1,     2,    -1,    4,   -1,  -1 }, // 1 符号位
  {  9,     2,    -1,    3,    6,  -1 }, // 2 整数部分
  {  9,     5,    -1,   -1,    6,  -1 }, // 3 左侧有整数的小数点
  { -1,     5,    -1,   -1,   -1,  -1 }, // 4 左侧无整数的小数点
  {  9,     5,    -1,   -1,    6,  -1 }, // 5 小数部分
  { -1,     8,     7,   -1,   -1,  -1 }, // 6 指数符号
  { -1,     8,    -1,   -1,   -1,  -1 }, // 7 指数符号位
  {  9,     8,    -1,   -1,   -1,  -1 }, // 8 指数整数部分
  {  9,    -1,    -1,   -1,   -1,  -1 }  // 9 结束空格
  
};

char* ok_char = " 1234567890+_.eE";

unsigned char check_char(char ch)
{
  int i = 0;
  int ok_char_len = strlen(ok_char);

  for(i = 0; i < ok_char_len; i++)
  {
    if(ch != ok_char[i])
      continue;
    else
     return true;
  }
    return false;
}

int is_digit(char c)
{
  for(char i = '0'; i < '9'; i++)
  {
    if(i != c) continue;
    else return true;
  }
  return false;

}

int char_to_input_type(char ch)
{
  if(ch == ' ') return SPACE;
  if(is_digit(ch)) return DIGIT;
  if(ch == 'e' || ch == 'E') return EXP;
  if(ch == '.') return DOT;
  if(ch == '-' || ch == '+') return SIGN;
  else return OTHER;
}

bool is_number(char *s)
{
  int state = 0;
  for (int i = 0; s[i] != '\0'; i++)
  {
    int input_type = char_to_input_type(s[i]);
    int next_state = transition[state][input_type];
    if (next_state == 0)
      return false;

    state = next_state;
  }
  // 可接受状态
  return (state == 2 || state == 3 || state == 5 || state == 8 || state == 9);
}

int main(int argc, char** argv)
{
  char test[][20] = {"+100", "5e2", "-123", "3.1416", "-1E-16", "0123",
                      "12e", "12e2", "1a3.14", "1.2.3", "+-5", "12e+5.4"};
  int n = sizeof(test) / sizeof(test[0]);

  for (int i = 0; i < n; i++) {
      printf("%s -> %s\n", test[i], is_number(test[i]) ? "true" : "false");
  }

 return 0;
}