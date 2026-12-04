# Run a script from a watch app

A Bangle.js app can ask the phone to do something by sending an intent, as it
does with Gadgetbridge on Android. Amazfish has no Android intents. Instead it
runs `~/harbour-amazfish-script.sh`, the same script as the **Custom Script**
button action:

```sh
~/harbour-amazfish-script.sh intent ACTION [KEY=VALUE ...]
```

`ACTION` is the `action` of the intent, and each `extra` value becomes one
`KEY=VALUE` argument. The script decides what to do; usually it calls
`dbus-send`.

`harbour-amazfish-script.sh` in this folder is an example. Change it to what
your phone has.

## Set it up

1. Copy the example and change the actions:

   ```sh
   cp contrib/intent/harbour-amazfish-script.sh ~/harbour-amazfish-script.sh
   ```

2. In Amazfish open **Settings > Application Settings**, turn on **Watch apps
   can run the custom script** and tap **Save Settings**. It is off by
   default, because any app on the watch can then start the script.
3. On the watch, install an app that sends intents, for example
   [Intentional](https://banglejs.com/apps/?id=intentional), and add an item
   with the action `camera`.

The example logs every call to `~/.local/share/harbour-amazfish-script.log`.

## Send an intent from your own watch app

```js
Bluetooth.println(JSON.stringify({t:"intent", action:"camera", extra:{mode:"front"}}));
```

The script gets `intent camera mode=front`.

## Example actions

| Action | What it does | Tested |
|---|---|---|
| `weather` | Amazfish sends the weather to the watch now | no |
| `calendar` | Amazfish sends the calendar to the watch now | no |
| `camera` | Sailfish OS: opens the camera app | no |

The values are plain arguments. Do not pass them to `eval` or `sh -c`.
