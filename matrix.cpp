#include <iostream>
#include <vector>
#include <string>

void opt_help(int argc, std::vector<std::string> argv_str){
  std::cout<<"matact {options} {parameters}\n"
          <<" options {--mul | --det}\n\n"
          <<" --mul\n"
          <<"u:\tmtxact --mul [A] m n [B] s k\n"
          <<"  m n - dimentions of mat A\n\n"
          <<" --det\n"
          <<"u:\tmtxact --det [A] m n\n"
          <<"  m n - dimentions of mat A\n";
  //
  // options {--mul | --det }
  // --mul
  //u:  mtxact --mul [A] m n [B] s k
  //  m n - dimentions of mat A
  // --det
  //u:  mtxact --det [A] m n
  //  m n - dimentions of mat A
}

std::vector<std::vector<double>> matrix_mul(std::vector<std::vector<double>> &A,
                                            std::vector<std::vector<double>> &B){
  if (A[0].size() != B.size()) {
    std::cout<<"Entered vector can not be multiplied\n";
    return std::vector<std::vector<double>>();
  }
  //c_ij = sigma(a_ik * b_kj)
  int c_m = A.size(), c_n = B[0].size();
  int iter_cnt = B.size();
  std::vector<std::vector<double>> C (c_m, std::vector<double>(c_n, 0));

  for (int i = 0; i < c_m; ++i){
    for (int j = 0; j < c_n; ++j){
      double curr_c = 0.0;
      for(int k = 0; k < iter_cnt; ++k){
        curr_c += A[i][k]*B[k][j];
      }
      C[i][j] = curr_c;
    }
  }
  return C;
}

//parse() is not made yet so we'll parce string in main()

void print_vec(const std::vector<std::vector<double>> &v){
  for(int i = 0; i < v.size(); ++i){
    for(int j = 0; j < v[0].size(); ++j){
      std::cout<< v[i][j] << ' ';
    }
    std::cout<<'\n';
  }
}

int opt_mul(int argc, std::vector<std::string> argv_str){
  if (not('0' <= argv_str[2][0] and argv_str[2][0] <= '9')) {
    argv_str.erase(std::next(argv_str.begin(), 2));
    argc--;
  }
  if (not('0' <= argv_str[4][0] and argv_str[4][0] <= '9')) {
    argv_str.erase(std::next(argv_str.begin(), 4));
    argc--;
  }

  for (int i = 0; i < argc; ++i){
     std::cout<<argv_str[i]<<' ';
  }
  //std::cout<<argv_str[2]<<argv_str[3]<<argv_str[4]<<argv_str[5]<<'\n';
  int m = std::stoi(argv_str[2]);
  int n = std::stoi(argv_str[3]);
  int s = std::stoi(argv_str[4]);
  int k = std::stoi(argv_str[5]);

  auto a = std::vector<std::vector<double>>(m, std::vector<double>(n));
  auto b = std::vector<std::vector<double>>(s, std::vector<double>(k));

  std::cout<<"First matrix\n";
  for(int i = 0; i < m; ++i){
    for(int j = 0; j < n; ++j){
      std::cin>>a[i][j];
    }
  }
  std::cout<<"Second matrix\n";
  for(int i = 0; i < s; ++i){
    for(int j = 0; j < k; ++j){
      std::cin>>b[i][j];
      }
    }

  std::vector<std::vector<double>> c = matrix_mul(a,b);
 
  print_vec(c);
  return 0;
}

//  1 2 3 4
//  5 6 7 8
//  9 1 2 3
//  4 5 6 7

void matrix_mk_minor(std::vector<std::vector<double>> &a,
                     std::vector<std::vector<double>> &M_ij, int i_, int j_){
  if(i_ >= a.size() or j_ >= a.size()){
    std::cout<<"Indexes of minoranta are out of range.\n";
    return;
  }
  for (int i = 0; i < a.size(); ++i){
    if (i == i_) {
      continue;
    }
    for (int j = 0; j < a[0].size(); ++j){
      if (j == j_) {
        continue;
      }
      int i_m = i, j_m = j; //M_ij has rang less by 1 from a
      if(j > j_){
        --j_m;
      }
      if(i > i_){
        --i_m;
      }
      M_ij[i_m][j_m] = a[i][j];
    }
  }
}

double matrix_det(std::vector<std::vector<double>> &a){
  double ans = 0;

  if(a.size() == 1){
    return a[0][0];
  }

  for(int j = 0; j < a[0].size(); ++j){
    std::vector<std::vector<double>> M_ij (a.size() - 1, std::vector<double>(a.size() - 1));
    matrix_mk_minor(a, M_ij, 0, j);
    ans = ans + a[0][j]*(j%2 == 0 ? 1.0 : -1.0)*matrix_det(M_ij);
  }
  return ans;
}

int opt_det(int argc, std::vector<std::string> argv_str){

  if (not('0' <= argv_str[2][0] and argv_str[2][0] <= '9')) {
    argv_str.erase(std::next(argv_str.begin(), 2));
    argc--;
  }
  int m = std::stoi(argv_str[2]);
  int n = std::stoi(argv_str[3]);

  auto a = std::vector<std::vector<double>>(m, std::vector<double>(n));

  std::cout<<"Matrix:\n";
  for(int i = 0; i < m; ++i){
    for(int j = 0; j < n; ++j){
      std::cin>>a[i][j];
    }
  }

  std::cout<<matrix_det(a)<<'\n';
  return 1;
}

int main(int argc, char* argv[]){
  // synopsys:
  // matact {options} {parameters}
  //
  // options {--mul | --det }
  // --mul
  //u:  mtxact --mul [A] m n [B] s k
  //  m n - dimentions of mat A
  // --det
  //u:  mtxact --det [A] m n
  //  m n - dimentions of mat A
  std::vector<std::string> argv_str = std::vector<std::string>(argc);
  for (int i = 0; i < argc; ++i){
    argv_str[i] = std::string(argv[i]);
    //std::cout<<argv_str[i] << ' ';
  }

  if(argc == 1) {
    std::cout<<"Not enough arguments see mtxact --help\n";
    return 0;
  }
  if(argv_str[1] == "--help"){
    opt_help(argc, argv_str);
    return 0;
  }
  if (argv_str[1] == "--mul") {
    opt_mul(argc, argv_str);
    return 0;
  }
  if (argv_str[1] == "--det") {
    opt_det(argc, argv_str);
    return 0;
  }

  std::cout<<"Option "<<argv_str[1]<<" is not understood. Try mtxact --help\n";
}
