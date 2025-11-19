"""
Sample Python file with various security vulnerabilities and code issues
that can be detected by CodeQL
"""

import os
import subprocess
import pickle
import sqlite3
import hashlib
from flask import Flask, request, render_template_string

app = Flask(__name__)

# SQL Injection vulnerability
def get_user_by_id(user_id):
    conn = sqlite3.connect('users.db')
    cursor = conn.cursor()
    # Vulnerable: SQL injection
    query = "SELECT * FROM users WHERE id = '" + user_id + "'"
    cursor.execute(query)
    return cursor.fetchone()

# Command Injection vulnerability
def execute_user_command(user_input):
    # Vulnerable: Command injection
    os.system("ls " + user_input)
    subprocess.call("echo " + user_input, shell=True)

# Path Traversal vulnerability
def read_user_file(filename):
    # Vulnerable: Path traversal
    with open("/var/data/" + filename, 'r') as f:
        return f.read()

# Insecure Deserialization
def load_user_data(data):
    # Vulnerable: Pickle deserialization
    return pickle.loads(data)

# Hardcoded Credentials
DATABASE_PASSWORD = "admin123"
API_KEY = "sk-1234567890abcdef"
SECRET_TOKEN = "MySecretToken123!"

# Weak Cryptography
def hash_password(password):
    # Vulnerable: Using MD5 for password hashing
    return hashlib.md5(password.encode()).hexdigest()

# Cross-Site Scripting (XSS)
@app.route('/greet')
def greet():
    name = request.args.get('name')
    # Vulnerable: XSS through template injection
    return render_template_string("<h1>Hello " + name + "</h1>")

# Unsafe eval usage
def calculate_expression(expr):
    # Vulnerable: Code injection through eval
    result = eval(expr)
    return result

# Information Exposure
def login(username, password):
    if username == "admin" and password == DATABASE_PASSWORD:
        print(f"Login successful for user: {username} with password: {password}")
        return True
    else:
        print(f"Login failed for user: {username} with password: {password}")
        return False

# Unvalidated Redirect
@app.route('/redirect')
def redirect_user():
    url = request.args.get('url')
    # Vulnerable: Open redirect
    return f"<script>window.location='{url}'</script>"

# Race Condition
import threading
counter = 0

def increment_counter():
    global counter
    # Vulnerable: Race condition
    temp = counter
    temp = temp + 1
    counter = temp

# Resource Leak
def process_file(filename):
    # Vulnerable: File not properly closed
    f = open(filename, 'r')
    data = f.read()
    return data
    # File handle not closed

# Insecure Random
import random

def generate_session_token():
    # Vulnerable: Using insecure random for security
    return random.randint(1000000, 9999999)

# Division by Zero
def divide_numbers(a, b):
    # Vulnerable: No check for division by zero
    return a / b

# Null Pointer Dereference
def get_user_name(user):
    # Vulnerable: No null check
    return user['name'].upper()

# Unreachable Code
def check_value(x):
    if x > 10:
        return "Greater"
    else:
        return "Lesser"
    print("This will never execute")  # Dead code

# Unused Variables
def calculate_total(price, quantity, discount):
    tax_rate = 0.15  # Unused variable
    total = price * quantity
    return total

# Empty Except Block
def risky_operation():
    try:
        result = 10 / 0
    except:
        pass  # Empty except block - swallows all errors

# Using exec
def execute_code(code_string):
    # Vulnerable: Arbitrary code execution
    exec(code_string)

# LDAP Injection
def ldap_search(username):
    import ldap
    # Vulnerable: LDAP injection
    search_filter = f"(uid={username})"
    return search_filter

# XML External Entity (XXE)
def parse_xml(xml_data):
    import xml.etree.ElementTree as ET
    # Vulnerable: XXE attack
    root = ET.fromstring(xml_data)
    return root

# Insecure SSL/TLS
import urllib.request
import ssl

def fetch_data(url):
    # Vulnerable: Disabled SSL verification
    context = ssl._create_unverified_context()
    response = urllib.request.urlopen(url, context=context)
    return response.read()

# Missing Authentication
@app.route('/admin/delete_user')
def delete_user():
    user_id = request.args.get('user_id')
    # Vulnerable: No authentication check
    return f"User {user_id} deleted"

# Insufficient Logging
def process_payment(card_number, amount):
    # Vulnerable: Sensitive operation without logging
    charge_card(card_number, amount)
    return "Payment processed"

def charge_card(card, amt):
    pass

if __name__ == '__main__':
    # Vulnerable: Debug mode in production
    app.run(debug=True, host='0.0.0.0')
