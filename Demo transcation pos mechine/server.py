from flask import Flask, request, jsonify, render_template
import sqlite3

app = Flask(__name__)

# Setup SQLite database connection
def init_db():
    conn = sqlite3.connect('transactions.db')
    cursor = conn.cursor()
    cursor.execute('''CREATE TABLE IF NOT EXISTS transactions (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,
                        nfc_data TEXT,
                        amount REAL,
                        timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)''')
    conn.commit()
    conn.close()

# Route to render the POS machine interface
@app.route('/')
def pos():
    return render_template('pos_interface.html')
# Route to handle NFC data sent from ESP8266 and process transaction

@app.route('/save_transaction', methods=['POST'])
def transaction():
    nfc_data = request.form.get('nfc_data')
    amount = request.form.get('amount')

    if nfc_data and amount:
        # Here you can add logic to save the transaction to the database
        print(f"Transaction Successful: UID={nfc_data}, Amount={amount}")
        return jsonify({"status": "success", "message": "Transaction completed"}), 200
        # Save the transaction in the database
    conn = sqlite3.connect('transactions.db')
    cursor = conn.cursor()
    cursor.execute("INSERT INTO transactions (nfc_data, amount) VALUES (?, ?)", (nfc_data, amount))
    conn.commit()
    conn.close()
 
    return jsonify({"status": "error", "message": "Missing data"}), 400



if __name__ == "__main__":
    init_db()
    app.run(debug=True, host='0.0.0.0', port=5001)

