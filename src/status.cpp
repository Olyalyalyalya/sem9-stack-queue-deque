#include "status.h"

namespace sem9 {

const char* status_text(Status status) {
    switch (status) {
        case Status::kOk:
            return "успешно";
        case Status::kOverflow:
            return "ОШИБКА: переполнение (overflow)";
        case Status::kUnderflow:
            return "ОШИБКА: опустошение (underflow)";
        case Status::kBadSize:
            return "ОШИБКА: недопустимый размер массива";
    }
    return "неизвестный статус";
}

}  // namespace sem9
