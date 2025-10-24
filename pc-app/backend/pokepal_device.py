"""
PokePal Device Communication Module

Handles serial communication with the PokePal device
"""

import serial
import serial.tools.list_ports
import json
import time
from typing import Optional, List, Dict, Any


class PokePalDevice:
    """Interface for communicating with PokePal hardware device"""

    def __init__(self, port: Optional[str] = None):
        self.port = port
        self.serial: Optional[serial.Serial] = None
        self.connected = False

    def find_device(self) -> Optional[str]:
        """Automatically find PokePal device on serial ports"""
        ports = serial.tools.list_ports.comports()

        for port in ports:
            # Try to identify PokePal by sending PING command
            try:
                test_serial = serial.Serial(port.device, 115200, timeout=1)
                test_serial.write(b"PING\n")
                response = test_serial.readline().decode('utf-8').strip()
                test_serial.close()

                if response == "OK PONG":
                    return port.device
            except (serial.SerialException, UnicodeDecodeError):
                continue

        return None

    def connect(self, port: Optional[str] = None) -> bool:
        """Connect to PokePal device"""
        if port:
            self.port = port
        elif not self.port:
            # Try to find device automatically
            self.port = self.find_device()

        if not self.port:
            return False

        try:
            self.serial = serial.Serial(self.port, 115200, timeout=2)
            time.sleep(0.5)  # Wait for device to stabilize
            self.connected = True
            return True
        except serial.SerialException:
            return False

    def disconnect(self):
        """Disconnect from device"""
        if self.serial:
            self.serial.close()
            self.serial = None
        self.connected = False

    def send_command(self, command: str) -> str:
        """Send command to device and get response"""
        if not self.connected or not self.serial:
            raise Exception("Not connected to device")

        # Send command
        self.serial.write(f"{command}\n".encode('utf-8'))
        self.serial.flush()

        # Read response
        response = self.serial.readline().decode('utf-8').strip()
        return response

    def parse_response(self, response: str) -> Dict[str, Any]:
        """Parse device response"""
        if response.startswith("OK "):
            data = response[3:]
            # Try to parse as JSON
            try:
                return {"status": "ok", "data": json.loads(data)}
            except json.JSONDecodeError:
                return {"status": "ok", "data": data}
        elif response.startswith("ERROR "):
            error = response[6:]
            return {"status": "error", "error": error}
        else:
            return {"status": "unknown", "raw": response}

    def ping(self) -> bool:
        """Test connection to device"""
        try:
            response = self.send_command("PING")
            return response == "OK PONG"
        except Exception:
            return False

    def get_info(self) -> Dict[str, Any]:
        """Get device information"""
        response = self.send_command("INFO")
        return self.parse_response(response)

    def list_pokemon(self) -> List[int]:
        """List all stored Pokemon slots"""
        response = self.send_command("LIST")
        parsed = self.parse_response(response)

        if parsed["status"] == "ok" and "data" in parsed:
            return parsed["data"].get("slots", [])
        return []

    def get_pokemon(self, slot: int) -> Optional[Dict[str, Any]]:
        """Get Pokemon data from specific slot"""
        response = self.send_command(f"GET {slot}")
        parsed = self.parse_response(response)

        if parsed["status"] == "ok":
            return parsed["data"]
        return None

    def delete_pokemon(self, slot: int) -> bool:
        """Delete Pokemon from specific slot"""
        response = self.send_command(f"DELETE {slot}")
        parsed = self.parse_response(response)
        return parsed["status"] == "ok"

    def format_storage(self) -> bool:
        """Format device storage (WARNING: erases all data!)"""
        response = self.send_command("FORMAT")
        parsed = self.parse_response(response)
        return parsed["status"] == "ok"

    def get_boxes(self) -> Dict[str, Any]:
        """Get box information"""
        response = self.send_command("BOXES")
        return self.parse_response(response)


# Singleton instance
_device_instance: Optional[PokePalDevice] = None


def get_device() -> PokePalDevice:
    """Get global device instance"""
    global _device_instance
    if _device_instance is None:
        _device_instance = PokePalDevice()
    return _device_instance
