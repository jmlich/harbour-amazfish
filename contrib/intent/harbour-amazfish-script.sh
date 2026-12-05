#!/bin/sh
# Example ~/harbour-amazfish-script.sh for the Amazfish "Custom Script".
#
# Amazfish runs this script with:
#   NUMBER                          the watch button was pressed NUMBER times
#   intent ACTION [KEY=VALUE ...]   a watch app sent an intent (Bangle.js)
#
# Change the actions below to what your phone has. See contrib/intent/README.md.

LOG="$HOME/.local/share/harbour-amazfish-script.log"
echo "$(date '+%F %T') $*" >> "$LOG"

amazfish() {
    dbus-send --session --type=method_call --dest=uk.co.piggz.amazfish /application "uk.co.piggz.amazfish.$@"
}

if [ "$1" != "intent" ]; then
    exit 0 # button presses: add your actions here
fi

case "$2" in
    weather)
        # send the weather to the watch now
        amazfish triggerSendWeather
        ;;
    calendar)
        amazfish updateCalendar
        ;;
    camera)
        # Sailfish OS: open the camera app (jolla-camera)
        dbus-send --session --type=method_call --dest=com.jolla.camera / com.jolla.camera.ui.showViewfinder
        ;;
    *)
        echo "unknown intent: $2" >> "$LOG"
        ;;
esac
