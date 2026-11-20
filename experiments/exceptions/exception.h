#include <exception>
#include <string>

class myException : public std::exception{
private: std::string errMessage;

public: 
    myException(std::string message):errMessage(message){}
    const char* what() const noexcept override;
};