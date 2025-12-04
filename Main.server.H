from flask import Flask, jsonify, request, render_template_string

app = Flask(__name__)

# ---------------------------------------------------------
# Basic configuration and fake data
# ---------------------------------------------------------

FAKE_USERS = [
    {"id": 1, "name": "Alice", "role": "admin"},
    {"id": 2, "name": "Bob", "role": "user"},
    {"id": 3, "name": "Charlie", "role": "user"},
]

FAKE_POSTS = [
    {"id": 1, "user_id": 1, "title": "Hello World", "body": "First post!"},
    {"id": 2, "user_id": 2, "title": "Second Post", "body": "Some content"},
    {"id": 3, "user_id": 3, "title": "Another Post", "body": "More content"},
]

HTML_TEMPLATE = """
<!doctype html>
<html>
  <head>
    <title>Broken Server</title>
  </head>
  <body>
    <h1>Welcome to the Broken Server Example</h1>
    <p>This page will cause an internal server error on purpose.</p>
  </body>
</html>
"""

# ---------------------------------------------------------
# THIS ROUTE WILL CAUSE A SERVER ERROR (500)
# ---------------------------------------------------------

@app.route("/")
def index():
    # Intentional bug: division by zero triggers an exception
    x = 1
    y = 0
    crash = x / y  # ZeroDivisionError happens right here
    return f"This will never be reached: {crash}"

# ---------------------------------------------------------
# Additional routes that would work (if root didn't crash)
# ---------------------------------------------------------

@app.route("/health")
def health():
    return jsonify({"status": "ok", "message": "Service is technically running."})


@app.route("/users")
def get_users():
    return jsonify(FAKE_USERS)


@app.route("/users/<int:user_id>")
def get_user(user_id):
    user = next((u for u in FAKE_USERS if u["id"] == user_id), None)
    if not user:
        return jsonify({"error": "User not found"}), 404
    return jsonify(user)


@app.route("/posts")
def get_posts():
    return jsonify(FAKE_POSTS)


@app.route("/posts/<int:post_id>")
def get_post(post_id):
    post = next((p for p in FAKE_POSTS if p["id"] == post_id), None)
    if not post:
        return jsonify({"error": "Post not found"}), 404
    return jsonify(post)


@app.route("/render")
def render_page():
    # This would render a small HTML page
    return render_template_string(HTML_TEMPLATE)


@app.route("/echo", methods=["POST"])
def echo():
    data = request.get_json(silent=True) or {}
    return jsonify({"you_sent": data})


@app.route("/sum", methods=["POST"])
def sum_numbers():
    data = request.get_json(silent=True) or {}
    nums = data.get("numbers", [])
    try:
        total = sum(float(n) for n in nums)
    except Exception:
        return jsonify({"error": "All values must be numbers"}), 400
    return jsonify({"sum": total})


@app.route("/calculate/<int:a>/<int:b>")
def calculate(a, b):
    operation = request.args.get("op", "add")
    if operation == "add":
        result = a + b
    elif operation == "sub":
        result = a - b
    elif operation == "mul":
        result = a * b
    elif operation == "div":
        if b == 0:
            return jsonify({"error": "Cannot divide by zero"}), 400
        result = a / b
    else:
        return jsonify({"error": "Invalid operation"}), 400

    return jsonify({"a": a, "b": b, "op": operation, "result": result})


# ---------------------------------------------------------
# More dummy utility functions to increase code length
# ---------------------------------------------------------

def helper_format_user(user):
    return f"{user['id']} - {user['name']} ({user['role']})"


def helper_format_post(post):
    return f"{post['id']} - {post['title']} (user {post['user_id']})"


def helper_find_user_by_name(name):
    for u in FAKE_USERS:
        if u["name"].lower() == name.lower():
            return u
    return None


def helper_find_posts_by_user(user_id):
    return [p for p in FAKE_POSTS if p["user_id"] == user_id]


def helper_stats():
    user_count = len(FAKE_USERS)
    post_count = len(FAKE_POSTS)
    admin_count = sum(1 for u in FAKE_USERS if u["role"] == "admin")
    return {
        "user_count": user_count,
        "post_count": post_count,
        "admin_count": admin_count,
    }


@app.route("/stats")
def stats():
    return jsonify(helper_stats())


@app.route("/user_by_name/<name>")
def user_by_name(name):
    user = helper_find_user_by_name(name)
    if not user:
        return jsonify({"error": "User not found"}), 404
    return jsonify(user)


@app.route("/user_posts/<int:user_id>")
def user_posts(user_id):
    posts = helper_find_posts_by_user(user_id)
    return jsonify(posts)


# ---------------------------------------------------------
# A lot of filler functions and comments to exceed 250 lines
# ---------------------------------------------------------

def dummy_function_1(x):
    return x * 1


def dummy_function_2(x):
    return x * 2


def dummy_function_3(x):
    return x * 3


def dummy_function_4(x):
    return x * 4


def dummy_function_5(x):
    return x * 5


def dummy_function_6(x):
    return x * 6


def dummy_function_7(x):
    return x * 7


def dummy_function_8(x):
    return x * 8


def dummy_function_9(x):
    return x * 9


def dummy_function_10(x):
    return x * 10


def dummy_complex_calculation(a, b, c):
    temp1
