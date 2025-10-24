"""
PokePal Web Server

Flask server providing REST API and web interface for PokePal device
"""

from flask import Flask, jsonify, request, send_from_directory
from flask_cors import CORS
import os
from typing import Dict, Any
from pokepal_device import get_device, PokePalDevice
from pokemon_decoder import PokemonDecoder

app = Flask(__name__, static_folder='../frontend')
CORS(app)

# Global device instance
device: PokePalDevice = get_device()


@app.route('/')
def index():
    """Serve the main web interface"""
    return send_from_directory(app.static_folder, 'index.html')


@app.route('/api/connect', methods=['POST'])
def connect():
    """Connect to PokePal device"""
    data = request.json or {}
    port = data.get('port')

    if device.connect(port):
        info = device.get_info()
        return jsonify({
            "status": "connected",
            "port": device.port,
            "info": info.get("data", {})
        })
    else:
        return jsonify({
            "status": "error",
            "message": "Could not connect to device"
        }), 404


@app.route('/api/disconnect', methods=['POST'])
def disconnect():
    """Disconnect from device"""
    device.disconnect()
    return jsonify({"status": "disconnected"})


@app.route('/api/status', methods=['GET'])
def status():
    """Get device connection status"""
    if device.connected and device.ping():
        info = device.get_info()
        return jsonify({
            "connected": True,
            "port": device.port,
            "info": info.get("data", {})
        })
    else:
        return jsonify({"connected": False})


@app.route('/api/pokemon', methods=['GET'])
def list_pokemon():
    """List all Pokemon on device"""
    if not device.connected:
        return jsonify({"error": "Not connected to device"}), 400

    try:
        slots = device.list_pokemon()
        pokemon_list = []

        for slot in slots:
            poke_data = device.get_pokemon(slot)
            if poke_data:
                decoded = PokemonDecoder.decode_pokemon(poke_data)
                decoded['slot'] = slot
                pokemon_list.append(decoded)

        return jsonify({
            "count": len(pokemon_list),
            "pokemon": pokemon_list
        })
    except Exception as e:
        return jsonify({"error": str(e)}), 500


@app.route('/api/pokemon/<int:slot>', methods=['GET'])
def get_pokemon(slot: int):
    """Get specific Pokemon by slot"""
    if not device.connected:
        return jsonify({"error": "Not connected to device"}), 400

    try:
        poke_data = device.get_pokemon(slot)
        if poke_data:
            decoded = PokemonDecoder.decode_pokemon(poke_data)
            decoded['slot'] = slot
            return jsonify(decoded)
        else:
            return jsonify({"error": "Pokemon not found"}), 404
    except Exception as e:
        return jsonify({"error": str(e)}), 500


@app.route('/api/pokemon/<int:slot>', methods=['DELETE'])
def delete_pokemon(slot: int):
    """Delete Pokemon from device"""
    if not device.connected:
        return jsonify({"error": "Not connected to device"}), 400

    try:
        if device.delete_pokemon(slot):
            return jsonify({"status": "deleted", "slot": slot})
        else:
            return jsonify({"error": "Delete failed"}), 500
    except Exception as e:
        return jsonify({"error": str(e)}), 500


@app.route('/api/boxes', methods=['GET'])
def get_boxes():
    """Get box information"""
    if not device.connected:
        return jsonify({"error": "Not connected to device"}), 400

    try:
        boxes_data = device.get_boxes()
        return jsonify(boxes_data)
    except Exception as e:
        return jsonify({"error": str(e)}), 500


@app.route('/api/format', methods=['POST'])
def format_storage():
    """Format device storage (WARNING: erases all data!)"""
    if not device.connected:
        return jsonify({"error": "Not connected to device"}), 400

    try:
        if device.format_storage():
            return jsonify({"status": "formatted"})
        else:
            return jsonify({"error": "Format failed"}), 500
    except Exception as e:
        return jsonify({"error": str(e)}), 500


@app.route('/api/species/<int:species_id>')
def get_species_info(species_id: int):
    """Get species information"""
    generation = request.args.get('gen', 1, type=int)
    species_name = PokemonDecoder.get_species_name(species_id, generation)

    return jsonify({
        "id": species_id,
        "name": species_name,
        "generation": generation
    })


# Static file serving
@app.route('/<path:path>')
def serve_static(path):
    """Serve static files"""
    return send_from_directory(app.static_folder, path)


def main():
    """Start the web server"""
    print("PokePal Web Server")
    print("==================")
    print("Starting server on http://localhost:5000")
    print("\nLooking for PokePal device...")

    # Try to auto-connect on startup
    if device.connect():
        print(f"✓ Connected to device on {device.port}")
    else:
        print("✗ No device found - connect manually via web interface")

    print("\nOpen http://localhost:5000 in your browser")

    app.run(host='0.0.0.0', port=5000, debug=True)


if __name__ == '__main__':
    main()
