import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
@login_required
def index():
    """Show portfolio of stocks"""
    if request.method == "POST":
        action = request.form.get("action")
        if action == "increase":
            add_cash = request.form.get("add")
            if add_cash and add_cash.isdigit() and int(add_cash) > 0:
                user_cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])
                user_cash = user_cash[0]["cash"]
                new_cash = user_cash + int(add_cash)
                add_cash = int(add_cash)
                db.execute("UPDATE users SET cash = ? WHERE id = ?", new_cash, session["user_id"])
                return redirect("/")
            else:
                return apology("invalid number", 403)
    else:
        stats = db.execute(
            "SELECT UPPER(stock_symbol) AS stock_symbol, SUM(shares) AS total_shares FROM transactions WHERE user_id = ? GROUP BY UPPER(stock_symbol)", session["user_id"])
        totalStockValue = 0
        for stock in stats:
            stock_info = lookup(stock["stock_symbol"])
            stock["current_price"] = stock_info["price"]
            stock["total_value"] = stock_info["price"] * stock["total_shares"]
            totalStockValue += stock["total_value"]
        cashBalance = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])

        cashBalance = cashBalance[0]["cash"]
        total = cashBalance + totalStockValue
        return render_template("index.html", allstats=stats, cashBalance=cashBalance, total=total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        stock = request.form.get("symbol")
        shares = request.form.get("shares")

        if not stock or not shares:
            return apology("Missing stock symbol or number of shares", 400)

        try:
            shares_float = float(shares)
        except ValueError:
            return apology("Invalid number of shares", 400)

        if not shares_float.is_integer() or shares_float < 1:
            return apology("Invalid number of shares", 400)

        shares_int = int(shares_float)

        lookUpStock = lookup(stock)
        if not lookUpStock:
            return apology("Stock not found", 400)

        priceOfStockInDigit = float(lookUpStock["price"])
        totalPrice = priceOfStockInDigit * shares_int

        usersCashResult = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])
        usersCash = usersCashResult[0]["cash"]

        if totalPrice > usersCash:
            return apology("Not enough money", 400)
        else:
            newCash = usersCash - totalPrice
            db.execute("UPDATE users SET cash = ? WHERE id = ?", newCash, session["user_id"])
            db.execute("INSERT INTO transactions (user_id, stock_symbol, shares, price, timestamp) VALUES(?,?,?,?,CURRENT_TIMESTAMP)",
                       session["user_id"],
                       stock,
                       shares_int,
                       priceOfStockInDigit)
            db.execute("INSERT INTO history (user_id, stock_symbol, shares, price, transaction_type) VALUES(?,?,?,?, 'BUY')",
                       session["user_id"],
                       stock,
                       shares_int,
                       priceOfStockInDigit)
            return redirect("/")

    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    history = db.execute(
        "SELECT * FROM history WHERE user_id = ? ORDER BY transaction_time", session["user_id"])
    return render_template("history.html", history=history)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol")

        if not symbol:
            return apology("Please provide a ticker symbol", 400)
        stock = lookup(symbol)
        if stock != None:
            return render_template("quoted.html", stock=stock)
        else:
            return apology("No Stock found with this name", 400)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    countUser = db.execute(
        "SELECT COUNT(*) AS count FROM users WHERE username = ?", request.form.get("username"))

    if request.method == "POST":

        if not request.form.get("username"):
            return apology("must provide username", 400)

        elif not request.form.get("password"):
            return apology("must provide password", 400)
        elif request.form.get("password") != request.form.get("confirmation"):
            return apology("password do not match", 400)
        elif (countUser[0]["count"]) != 0:
            return apology("you are already registered", 400)
        hashed_pass = generate_password_hash(request.form.get("password"))
        db.execute("INSERT INTO users (username, hash) VALUES ( ?, ? )",
                   request.form.get("username"), hashed_pass)
        user = db.execute("SELECT * FROM users WHERE username = ?", request.form.get("username"))
        session["user_id"] = user[0]["id"]
        return redirect("/")

    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    symbols = db.execute(
        "SELECT UPPER(stock_symbol) AS stock_symbol, SUM(shares) AS total_shares FROM transactions WHERE user_id = ? GROUP BY UPPER(stock_symbol)", session["user_id"])

    allStocks = []
    for stock in (symbol["stock_symbol"] for symbol in symbols):
        allStocks.append(stock)

    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        total_sum = db.execute(
            "SELECT UPPER(stock_symbol) AS stock_symbol, SUM(shares) AS total_shares FROM transactions WHERE user_id = ? GROUP BY UPPER(stock_symbol) HAVING UPPER(stock_symbol) = ?",
            session["user_id"],
            request.form.get("symbol")
        )
        shares_to_sell = int(request.form.get("shares"))

        if not total_sum:
            return apology("No shares found for the selected stock", 400)

        if not symbol or not request.form.get("shares") or symbol not in allStocks:
            return apology("Invalid stock or/and quantity", 400)

        elif total_sum[0]["total_shares"] < shares_to_sell:
            return apology("You want to sell more shares than you have", 400)

        else:
            currentSymbolInfos = lookup(symbol)
            currentValue = currentSymbolInfos["price"]
            moneyToGet = currentValue * shares_to_sell

            sharesAfterSell = total_sum[0]["total_shares"] - shares_to_sell
            db.execute("UPDATE users SET cash = cash + ? WHERE id = ?",
                       moneyToGet, session["user_id"])

            if total_sum[0]["total_shares"] == shares_to_sell:
                db.execute("DELETE FROM transactions WHERE stock_symbol = ? AND user_id = ?",
                           symbol, session["user_id"])
            else:
                db.execute("UPDATE transactions SET shares = ? WHERE user_id = ? AND stock_symbol = ?",
                           sharesAfterSell, session["user_id"], symbol)

            db.execute("INSERT INTO history (user_id, stock_symbol, shares, price, transaction_type) VALUES(?,?,?,?, 'SELL')",
                       session["user_id"],
                       symbol,
                       shares_to_sell,
                       currentValue)
            return redirect("/")
    else:
        return render_template("sell.html", symbols=symbols)
