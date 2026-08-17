const state = { loggedIn: false, books: [], students: [], issues: [] };

const api = async (path, options = {}) => {
    const res = await fetch(path, {
        headers: { "Content-Type": "application/json" },
        ...options
    });
    return res.json();
};

const formData = (form) => Object.fromEntries(new FormData(form).entries());

document.querySelectorAll(".sidebar button").forEach((button) => {
    button.addEventListener("click", () => {
        document.querySelectorAll(".sidebar button").forEach((item) => item.classList.remove("active"));
        document.querySelectorAll(".view").forEach((item) => item.classList.remove("active"));
        button.classList.add("active");
        document.getElementById(button.dataset.view).classList.add("active");
    });
});

document.getElementById("loginForm").addEventListener("submit", async (event) => {
    event.preventDefault();
    const result = await api("/api/login", {
        method: "POST",
        body: JSON.stringify({
            username: document.getElementById("username").value,
            password: document.getElementById("password").value
        })
    });
    state.loggedIn = result.ok;
    document.getElementById("loginStatus").textContent = result.message;
    if (result.ok) refresh();
});

document.getElementById("bookForm").addEventListener("submit", async (event) => {
    event.preventDefault();
    const data = formData(event.target);
    data.totalCopies = Number(data.totalCopies);
    await api("/api/books", { method: "POST", body: JSON.stringify(data) });
    event.target.reset();
    refresh();
});

document.getElementById("studentForm").addEventListener("submit", async (event) => {
    event.preventDefault();
    await api("/api/students", { method: "POST", body: JSON.stringify(formData(event.target)) });
    event.target.reset();
    refresh();
});

document.getElementById("issueForm").addEventListener("submit", async (event) => {
    event.preventDefault();
    const data = formData(event.target);
    data.bookId = Number(data.bookId);
    data.studentId = Number(data.studentId);
    await api("/api/issues", { method: "POST", body: JSON.stringify(data) });
    event.target.reset();
    refresh();
});

async function refresh() {
    state.books = await api("/api/books");
    state.students = await api("/api/students");
    state.issues = await api("/api/issues");
    render();
}

function render() {
    document.getElementById("bookCount").textContent = state.books.length;
    document.getElementById("studentCount").textContent = state.students.length;
    document.getElementById("issueCount").textContent = state.issues.length;

    document.getElementById("booksTable").innerHTML = state.books.map((book) => `
        <tr>
            <td>${book.id}</td>
            <td>${book.title}</td>
            <td>${book.author}</td>
            <td>${book.isbn}</td>
            <td>${book.availableCopies}/${book.totalCopies}</td>
            <td><button class="danger" onclick="deleteBook(${book.id})">Delete</button></td>
        </tr>
    `).join("");

    document.getElementById("studentsTable").innerHTML = state.students.map((student) => `
        <tr>
            <td>${student.id}</td>
            <td>${student.name}</td>
            <td>${student.email}</td>
            <td>${student.department}</td>
        </tr>
    `).join("");

    document.getElementById("issuesTable").innerHTML = state.issues.map((issue) => `
        <tr>
            <td>${issue.id}</td>
            <td>${issue.bookTitle}</td>
            <td>${issue.studentName}</td>
            <td>${issue.issueDate}</td>
            <td>${issue.returnDate || "-"}</td>
            <td>${issue.status}</td>
            <td>${issue.status === "ISSUED" ? `<button onclick="returnBook(${issue.id})">Return</button>` : ""}</td>
        </tr>
    `).join("");
}

async function deleteBook(id) {
    await api("/api/books/delete", { method: "POST", body: JSON.stringify({ id }) });
    refresh();
}

async function returnBook(issueId) {
    await api("/api/issues/return", { method: "POST", body: JSON.stringify({ issueId }) });
    refresh();
}
