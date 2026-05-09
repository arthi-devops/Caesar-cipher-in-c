from flask import Flask, request, send_from_directory
import subprocess

app = Flask(__name__)

@app.route('/')
def home():
    return send_from_directory('.', 'index.html')

@app.route('/encrypt.html')
def encrypt_page():
    return send_from_directory('.', 'encrypt.html')

@app.route('/decrypt.html')
def decrypt_page():
    return send_from_directory('.', 'decrypt.html')

@app.route('/style.css')
def style():
    return send_from_directory('.', 'style.css')

@app.route('/script.js')
def script():
    return send_from_directory('.', 'script.js')

@app.route('/encrypt.js')
def encrypt_script():
    return send_from_directory('.', 'encrypt.js')


@app.route('/decrypt', methods=['POST'])
def decrypt():

    data = request.json
    text = data['text']

    process = subprocess.Popen(
        ['brute_force.exe'],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        text=True
    )

    output, _ = process.communicate(text)

    return "<pre>" + output + "</pre>"


@app.route('/encrypt', methods=['POST'])
def encrypt():

    data = request.json
    text = data['text']
    key = data['key']

    process = subprocess.Popen(
        ['encrypt.exe'],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        text=True
    )

    output, _ = process.communicate(text + "\n" + key)

    return "<pre>" + output + "</pre>"


app.run(port=5000)