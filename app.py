from flask import *
import mysql.connector
import json

app = Flask(__name__)

credentials = json.load(open("credentials.json", "r"))
@app.get('/leaderboard')
def get_leaderboard():
    database = mysql.connector.connect(
        host=credentials["host"],
        user=credentials["user"],
        passwd=credentials["password"],
        database=credentials["database"]
    )
    cursor = database.cursor(dictionary=True)

    # Query to return the entries with the 10 highest scores from the leaderboard table
    query = "SELECT * FROM leaderboard ORDER BY score DESC LIMIT 10;"

    cursor.execute(query)
    data = cursor.fetchall()

    cursor.close()
    database.close()
    return jsonify(data)

@app.post('/post-score')
def post_score():
    data = request.get_json()
    player_name = data.get('player_name')
    score = data.get('score')

    database = mysql.connector.connect(
        host=credentials["host"],
        user=credentials["user"],
        passwd=credentials["password"],
        database=credentials["database"]
    )
    cursor = database.cursor()

    # Query to insert new highscore entry into the leaderboard table
    query = "INSERT INTO leaderboard (player_name, score) VALUES (%s, %s);"

    cursor.execute(query, (player_name, score))
    database.commit()

    cursor.close()
    database.close()
    return jsonify({"Message": "Highscore added!"}), 201

@app.delete('/reset-leaderboard')
def reset_leaderboard():
    database = mysql.connector.connect(
        host=credentials["host"],
        user=credentials["user"],
        passwd=credentials["password"],
        database=credentials["database"]
    )
    cursor = database.cursor()

    # Query to delete all entries in the leaderboard table
    query = "DELETE FROM leaderboard;"

    cursor.execute(query)
    database.commit()

    cursor.close()
    database.close()
    return jsonify({"Message": "Leaderboard entries deleted."})

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=5000)
