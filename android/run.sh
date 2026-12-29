#!/system/bin/sh
# Runs inside Android as soon as it is up. With BTW=setup it installs the game, once;
# otherwise it starts the game, and turns the machine off when the game is closed.
PATH=/sbin:/system/bin:/system/xbin
game=com.CubeTanks.CubeTanks

setup() {
  # Only the game, across the whole screen
  settings put global policy_control "immersive.full=*"
  settings put secure immersive_mode_confirmations confirmed
  settings put secure accessibility_large_pointer_icon 1
  settings put system screen_off_timeout 2147483647
  settings put global stay_on_while_plugged_in 7
  settings put global package_verifier_enable 0
  settings put global airplane_mode_on 1
  settings put global wifi_on 0
  # Nothing of this is needed, and all of it takes time and memory
  for p in com.android.vending com.google.android.gms com.google.android.gsf \
    com.google.android.gsf.login com.google.android.googlequicksearchbox com.google.android.gm \
    com.google.android.youtube com.google.android.setupwizard com.google.android.feedback \
    com.google.android.partnersetup com.google.android.backuptransport com.google.android.onetimeinitializer \
    com.google.android.syncadapters.calendar com.google.android.syncadapters.contacts \
    com.google.android.configupdater com.android.chrome com.farmerbb.taskbar.androidx86 \
    com.farmerbb.taskbar com.android.calendar com.android.deskclock com.android.email \
    com.android.dialer com.android.contacts com.android.gallery3d com.android.camera2 \
    com.android.bluetooth com.android.printspooler com.android.wallpaper.livepicker; do
    pm disable "$p" >/dev/null 2>&1
  done
  pm install -g /data/local/btw/game.apk 2>&1 | tail -n 1 > /dev/ttyS1
  sync
  reboot -p
}

off() {
  # Leaving the game is what makes it save
  input keyevent KEYCODE_HOME
  sleep 1.5
  sync
  sleep 0.2
  sync
  echo o > /proc/sysrq-trigger
  sleep 5
  reboot -p
}

play() {
  size=$(sed "s/.*video=\([0-9x]*\).*/\1/" /proc/cmdline)
  /btw/controls ${size%x*} ${size#*x} &
  controls=$!
  am start -n $game/com.unity3d.player.UnityPlayerNativeActivity
  sleep 5
  while [ -d /proc/$controls ] && pidof $game >/dev/null; do sleep 0.5; done
  off
}

case "$(cat /proc/cmdline)" in
  *BTW=setup*) setup ;;
  *BTW=play*) play ;;
esac
