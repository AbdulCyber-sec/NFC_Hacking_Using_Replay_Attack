from flask import Flask, request, jsonify, render_template
import sqlite3
from datetime import datetime

app = Flask(__name__)

# Initialize the SQLite database
def init_db():
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute('''CREATE TABLE IF NOT EXISTS nfc_data (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,
                        uid TEXT NOT NULL,
                        card_type TEXT NOT NULL,
                        uid_length INTEGER,
                        expiration_date TEXT,
                        date_time TEXT
                     )''')
    conn.commit()
    conn.close()

# Route to save NFC data
@app.route('/save_nfc_data', methods=['POST'])
def save_nfc_data():
    nfc_data = request.form.get("nfc_data")
    if not nfc_data:
        return jsonify({"status": "error", "message": "No NFC data provided"}), 400
    
    # Parse the NFC data
    try:
        uid, card_type, uid_length, expiration_date, date_time = nfc_data.split(",")
    except ValueError:
        return jsonify({"status": "error", "message": "Invalid NFC data format"}), 400
    
    # Save the parsed data to SQLite
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute("INSERT INTO nfc_data (uid, card_type, uid_length, expiration_date, date_time) VALUES (?, ?, ?, ?, ?)",
                   (uid, card_type, int(uid_length), expiration_date, date_time))
    conn.commit()
    conn.close()

    return jsonify({"status": "success", "message": "NFC data saved successfully"})

# Route to view all saved NFC data (JSON)
@app.route('/view_nfc_data', methods=['GET'])
def view_nfc_data():
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute("SELECT * FROM nfc_data")
    rows = cursor.fetchall()
    conn.close()
    
    data = []
    for row in rows:
        data.append({
            "id": row[0],
            "uid": row[1],
            "card_type": row[2],
            "uid_length": row[3],
            "expiration_date": row[4],
            "date_time": row[5]
        })
    
    return jsonify(data)

# Route to render the HTML page
@app.route('/')
def index():
    return render_template('index.html')

if __name__ == '__main__':
    init_db()
    app.run(host='0.0.0.0', port=5000)
from flask import Flask, request, jsonify, render_template
import sqlite3
from datetime import datetime

app = Flask(__name__)

# Initialize the SQLite database
def init_db():
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute('''CREATE TABLE IF NOT EXISTS nfc_data (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,
                        uid TEXT NOT NULL,
                        card_type TEXT NOT NULL,
                        uid_length INTEGER,
                        expiration_date TEXT,
                        date_time TEXT
                     )''')
    conn.commit()
    conn.close()

# Route to save NFC data
@app.route('/save_nfc_data', methods=['POST'])
def save_nfc_data():
    nfc_data = request.form.get("nfc_data")
    if not nfc_data:
        return jsonify({"status": "error", "message": "No NFC data provided"}), 400
    
    # Parse the NFC data
    try:
        uid, card_type, uid_length, expiration_date, date_time = nfc_data.split(",")
    except ValueError:
        return jsonify({"status": "error", "message": "Invalid NFC data format"}), 400
    
    # Save the parsed data to SQLite
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute("INSERT INTO nfc_data (uid, card_type, uid_length, expiration_date, date_time) VALUES (?, ?, ?, ?, ?)",
                   (uid, card_type, int(uid_length), expiration_date, date_time))
    conn.commit()
    conn.close()

    return jsonify({"status": "success", "message": "NFC data saved successfully"})

# Route to view all saved NFC data (JSON)
@app.route('/view_nfc_data', methods=['GET'])
def view_nfc_data():
    conn = sqlite3.connect("nfc_data.db")
    cursor = conn.cursor()
    cursor.execute("SELECT * FROM nfc_data")
    rows = cursor.fetchall()
    conn.close()
    
    data = []
    for row in rows:
        data.append({
            "id": row[0],
            "uid": row[1],
            "card_type": row[2],
            "uid_length": row[3],
            "expiration_date": row[4],
            "date_time": row[5]
        })
    
    return jsonify(data)

# Route to render the HTML page
@app.route('/')
def index():
    return render_template('index.html')

if __name__ == '__main__':
    init_db()
    app.run(host='0.0.0.0', port=5000)

