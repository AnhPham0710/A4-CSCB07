#include "CoOpFee.h"

CoOpFee::CoOpFee(int position, int fee)
                : Tile{position, "Co-Op fee"}
                , fee{fee} {}

string CoOpFee::onLandMessage(string player) {
    return player + " needs to pay their Co-Op fee for this semester.";
}

string CoOpFee::landed(string player) {
    return "Payment " + player + " Bank " + to_string(fee);
}