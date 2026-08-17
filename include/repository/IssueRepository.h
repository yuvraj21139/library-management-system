#pragma once

#include "database/MySQLDatabase.h"
#include "model/Models.h"

#include <vector>

class IssueRepository {
public:
    explicit IssueRepository(MySQLDatabase& db);

    std::vector<Issue> list();
    bool issueBook(int bookId, int studentId);
    bool returnBook(int issueId);
    int findIssuedBookId(int issueId);

private:
    MySQLDatabase& db_;
};
