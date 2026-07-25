#include <stdlib.h>
#include <chrono>
#include <ctime>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>


time_t parseDateTime(const std::string& datetimeString, const std::string& format){
    std::tm tmStruct {
    };
    std::istringstream ss(datetimeString);
    ss >> std::get_time(&tmStruct, format.c_str());
    return mktime(&tmStruct);
}

//Util function to determine if the year is a leap year
bool is_leap_year(int year){
    bool leap_year=false;
    if ((year%4 == 0 && year%100 !=0) || (year%400==0) ){
        leap_year=true;
    }
    return leap_year;
}


//Util function to calculate seconds in a year
double seconds_in_year(std::time_t t_diff, std::time_t t_now){

    //epoch time to calendar time
    const tm* tmPtr = std::gmtime(&t_now);
    int year = tmPtr->tm_year+1900;


    
    long long s_in_y; //seconds in a year 
    long long s_in_m_short,s_in_m_long, s_in_m_leap, s_in_m_feb_leap,s_in_m_feb; //seconds for different months

    s_in_m_short=60*60*24*30;
    s_in_m_long=60*60*24*31;
    s_in_m_feb_leap=60*60*24*29;
    s_in_m_feb=60*60*24*28;

    //check if its a leap year
    if(is_leap_year(year)){
        s_in_y=s_in_m_short*4+s_in_m_feb_leap+s_in_m_long*7;
    }else{
        s_in_y=s_in_m_short*4+s_in_m_feb+s_in_m_long*7;
    };

    return double(t_diff)/s_in_y;
}

double calc_time_to_maturity(std::string date){
    std::time_t today=std::time(nullptr);
    
    std::time_t mdate= parseDateTime(date, "%d/%m/%Y");

    return seconds_in_year((mdate-today), today);
    
}

//Cumulative Distribution Function (CDF) > N(d)
//calculates the probability that a random variable from a 
//standard normal distribution (with a mean of 0 and a 
//standard deviation of 1) will be less than or equal to d
double cdf_N(double d){
   return std::erf((std::sqrt(2)*d)/2)/2+0.5;
}

//d1 no yearly divident
//sigma: volatility
// K: Strike Price
//r: Annual risk-free interest rate
//T: Time to expiration in years
double d1(double sigma,double T, double S, double K, double r){
            return (std::log(S/K)+((r+((sigma*sigma)/2)*T)))/(sigma*std::sqrt(T));
}

//d1 with yearly divident
//sigma: volatility
// K: Strike Price
//r: Annual risk-free interest rate
//T: Time to expiration in years
//q: Annual dividend yield
double d1(double sigma,double T, double S, double K, double r, double q){
            return (std::log(S/K)+(((r-q)+((sigma*sigma)/2)*T)))/(sigma*std::sqrt(T));
}

double d2(double d1, double sigma, double T){
    return d1- (sigma * std::sqrt(T));
}

//function for calculating the fair value of a call option no yearly divident
double C(double sigma, double S, double K, double r, double T){
    return (S* cdf_N(d1(sigma,T, S,K,r)))-((K*cdf_N(d2(d1(sigma,T, S,K,r),sigma, T)))/std::exp(r*T));
}

//function for calculating the expected Put price
double P(double sigma, double S, double K, double r, double T){
    return (((K*cdf_N(-1*d2(d1(sigma,T, S,K,r),sigma, T)))/std::exp(r*T))-(S*cdf_N(-1*d1(sigma,T, S,K,r))));
}


int main(){

    std::cout << "Start of the Black-Schole Option Pricer" << std::endl;
    std::cout << "Calc Date to maturity" << std::endl;

    double test=calc_time_to_maturity("15/09/2026");
    
    std::cout << test << std::endl;

    //Test

    double c=C(0.2,100,100,0.05,1);
    double p=P(0.2,100,100,0.05,1);

    std::cout << c << std::endl;

    std::cout << p << std::endl;
    return 0;
}