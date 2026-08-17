#include "repository/IssueRepository.h"

IssueRepository::IssueRepository(MySQLDatabase& db) : db_(db) {}

std::vector<Issue> IssueRepository::list() {
    MYSQL_STMT* stmt = db_.prepare(
        "SELECT i.id, i.book_id, i.student_id, b.title, s.name, "
        "DATE_FORMAT(i.issue_date, '%Y-%m-%d'), IFNULL(DATE_FORMAT(i.return_date, '%Y-%m-%d'), ''), i.status "
        "FROM issues i JOIN books b ON b.id = i.book_id JOIN students s ON s.id = i.student_id ORDER BY i.id DESC");
    std::vector<Issue> issues;
    if (mysql_stmt_execute(stmt)) {
        mysql_stmt_close(stmt);
        return issues;
    }

    Issue issue;
    char bookTitle[151]{};
    char studentName[101]{};
    char issueDate[11]{};
    char returnDate[11]{};
    char status[9]{};
    unsigned long lengths[5]{};
    MYSQL_BIND result[8]{};
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = &issue.id;
    result[1].buffer_type = MYSQL_TYPE_LONG;
    result[1].buffer = &issue.bookId;
    result[2].buffer_type = MYSQL_TYPE_LONG;
    result[2].buffer = &issue.studentId;
    result[3].buffer_type = MYSQL_TYPE_STRING;
    result[3].buffer = bookTitle;
    result[3].buffer_length = sizeof(bookTitle);
    result[3].length = &lengths[0];
    result[4].buffer_type = MYSQL_TYPE_STRING;
    result[4].buffer = studentName;
    result[4].buffer_length = sizeof(studentName);
    result[4].length = &lengths[1];
    result[5].buffer_type = MYSQL_TYPE_STRING;
    result[5].buffer = issueDate;
    result[5].buffer_length = sizeof(issueDate);
    result[5].length = &lengths[2];
    result[6].buffer_type = MYSQL_TYPE_STRING;
    result[6].buffer = returnDate;
    result[6].buffer_length = sizeof(returnDate);
    result[6].length = &lengths[3];
    result[7].buffer_type = MYSQL_TYPE_STRING;
    result[7].buffer = status;
    result[7].buffer_length = sizeof(status);
    result[7].length = &lengths[4];

    mysql_stmt_bind_result(stmt, result);
    while (mysql_stmt_fetch(stmt) == 0) {
        issue.bookTitle.assign(bookTitle, lengths[0]);
        issue.studentName.assign(studentName, lengths[1]);
        issue.issueDate.assign(issueDate, lengths[2]);
        issue.returnDate.assign(returnDate, lengths[3]);
        issue.status.assign(status, lengths[4]);
        issues.push_back(issue);
    }
    mysql_stmt_close(stmt);
    return issues;
}

bool IssueRepository::issueBook(int bookId, int studentId) {
    MYSQL_STMT* stmt = db_.prepare("INSERT INTO issues (book_id, student_id, issue_date, status) VALUES (?, ?, CURDATE(), 'ISSUED')");
    MYSQL_BIND params[2]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &bookId;
    params[1].buffer_type = MYSQL_TYPE_LONG;
    params[1].buffer = &studentId;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}

bool IssueRepository::returnBook(int issueId) {
    MYSQL_STMT* stmt = db_.prepare("UPDATE issues SET return_date = CURDATE(), status = 'RETURNED' WHERE id = ? AND status = 'ISSUED'");
    MYSQL_BIND params[1]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &issueId;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt) && mysql_stmt_affected_rows(stmt) == 1;
    mysql_stmt_close(stmt);
    return ok;
}

int IssueRepository::findIssuedBookId(int issueId) {
    MYSQL_STMT* stmt = db_.prepare("SELECT book_id FROM issues WHERE id = ? AND status = 'ISSUED'");
    MYSQL_BIND params[1]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &issueId;
    int bookId = 0;
    MYSQL_BIND result[1]{};
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = &bookId;
    if (mysql_stmt_bind_param(stmt, params) || mysql_stmt_execute(stmt) || mysql_stmt_bind_result(stmt, result) || mysql_stmt_fetch(stmt) != 0) {
        bookId = 0;
    }
    mysql_stmt_close(stmt);
    return bookId;
}
