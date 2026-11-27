#pragma once
#include <string>
#include <sqlite_orm/sqlite_orm.h>
#include "User.h"
#include "Message.h"

struct MessageStatusHistory {
    int id = 0;
    int messageId = 0;
    std::string fromStatus;
    std::string toStatus;
    std::string changedAt;
};

inline auto createStorage(const std::string& filename) {
    using namespace sqlite_orm;
    return make_storage(
        filename,
        make_table(
            "User",
            make_column("id", &User::id, primary_key().autoincrement()),
            make_column("username", &User::username, not_null()),
            make_column("email", &User::email, not_null()),
            make_column("status", &User::status, not_null())
        ),
        make_table(
            "Message",
            make_column("id", &Message::id, primary_key().autoincrement()),
            make_column("userId", &Message::userId),
            make_column("sentAt", &Message::sentAt, not_null()),
            make_column("content", &Message::content, not_null()),
            make_column("sizeBytes", &Message::sizeBytes),
            foreign_key(&Message::userId).references(&User::id)
        ),
        make_table(
            "MessageStatusHistory",
            make_column("id", &MessageStatusHistory::id, primary_key().autoincrement()),
            make_column("messageId", &MessageStatusHistory::messageId),
            make_column("fromStatus", &MessageStatusHistory::fromStatus, not_null()),
            make_column("toStatus", &MessageStatusHistory::toStatus, not_null()),
            make_column("changedAt", &MessageStatusHistory::changedAt, not_null()),
            foreign_key(&MessageStatusHistory::messageId).references(&Message::id)
        )
    );
}