
from arduino.app_utils import *
import time

# ==================================
# HEARTBEAT LAB - Python Controller
# ==================================

# User settings

HEARTBEAT_ENABLED = True

HEARTBEAT_BPM = 85

# Prevent repeated commands
command_sent = False


def loop():

    global command_sent

    if not command_sent:

        # Send settings to Arduino
        Bridge.call(
            "set_heartbeat",
            HEARTBEAT_ENABLED,
            HEARTBEAT_BPM
        )

        print("--------------------------------")
        print("       HEARTBEAT LAB")
        print("--------------------------------")

        print("Heart Status:",
              "RUNNING" if HEARTBEAT_ENABLED else "STOPPED")

        print("Heartbeat Speed:", HEARTBEAT_BPM, "BPM")

        print("Command sent successfully!")

        command_sent = True

    time.sleep(0.1)


App.run(user_loop=loop)
