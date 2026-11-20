#include "exception.h"

const char* myException::what() const noexcept{
    return errMessage.data(); //exceptions what() funcs return type is const char*
}