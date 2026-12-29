<p align="center"><img src="icon.png" width="128" alt=""></p>

<h1 align="center">Block Tank Wars</h1>

*Block Tank Wars* is an Android game by Cube Software: tank battles in a small town made of
blocks, seen from above. It is no longer in the Play Store. This plays it on a Linux PC, in
full screen, with keyboard and mouse or with a gamepad.

It runs a small Android machine (QEMU) that shows nothing but the game, opens right in the
game's menu, and is gone when you leave the game. The game is not changed. The machine has no
internet connection, so there are no ads, and nothing is sent anywhere.

- [What you need](#what-you-need)
- [NixOS](#nixos) · [Debian, Ubuntu, Mint](#debian-ubuntu-mint) · [Fedora](#fedora) ·
  [Arch](#arch) · [Other Linux](#other-linux) · [Windows and macOS](#windows-and-macos) ·
  [On a phone](#on-a-phone)
- [Playing](#playing)
- [How it works](#how-it-works)
- [If something doesn't work](#if-something-doesnt-work)
- [Licenses](#licenses)

## What you need

The game itself. It is not in the git repository; the zip version of this project has it in
the folder `Game`.

| File | Size | SHA-256 |
| --- | --- | --- |
| `block-tank-wars-3-5.apk`, version 3.5 | 55 MB | `7412f64b0500de33a3dcc5025d58e64696f97a8ca1816b28c8a03798727daa42` |

Compare the checksum: many sites offer changed versions of this game ("MOD", "unlimited
money"). The original is signed by `O=CubeTanks`, and asks for internet and storage only.

Also a PC with virtualization turned on in its BIOS or UEFI (called SVM on AMD, VT-x on
Intel), about 3 GB of disk space and 2 GB of free memory. The processor draws the pictures,
so a quick one with several cores helps; the graphics card doesn't matter.

## NixOS

To just try it, without installing anything on your system (needs flakes turned on):

```sh
nix run github:KaleniG/block-tank-wars -- install ~/Downloads/block-tank-wars-3-5.apk
nix run github:KaleniG/block-tank-wars
```

To install it, add the flake and turn it on:

```nix
# flake.nix
inputs.block-tank-wars = {
  url = "github:KaleniG/block-tank-wars";
  inputs.nixpkgs.follows = "nixpkgs";
};
```

```nix
# NixOS configuration
imports = [ inputs.block-tank-wars.nixosModules.default ];
programs.block-tank-wars.enable = true;
```

or, with Home Manager:

```nix
imports = [ inputs.block-tank-wars.homeManagerModules.default ];
programs.block-tank-wars.enable = true;
```

Rebuild, then install the game itself once:

```sh
block-tank-wars install ~/Downloads/block-tank-wars-3-5.apk
```

After that, *Block Tank Wars* is in your app menu.

From the zip, without GitHub: `url = "path:/where/you/unpacked/block-tank-wars";`, or
`nix run path:. -- install` and then `nix run path:.` in the unpacked folder.

Options, with their defaults:

```nix
programs.block-tank-wars = {
  gameFolder = null;  # where the game and your progress go; e.g. "$HOME/Games/BlockTankWars"
                      # null: ~/.local/share/block-tank-wars
  package = …;        # the launcher itself
};
```

There is also `overlays.default`, which adds `pkgs.block-tank-wars`.

## Debian, Ubuntu, Mint

```sh
sudo apt install qemu-system-x86 qemu-system-gui zenity e2fsprogs curl libarchive-tools cpio gcc libc6-dev
sudo adduser "$USER" kvm    # then log out and back in
```

Then, in the folder with this README:

```sh
./block-tank-wars install    # with the .apk file behind it, if it is not in Game or Downloads
./block-tank-wars menu    # adds it to your app menu
./block-tank-wars         # starts it
```

The first command also downloads Android-x86, a free Android for PCs (740 MB).

## Fedora

```sh
sudo dnf install qemu-kvm qemu-ui-gtk qemu-audio-pa zenity e2fsprogs curl bsdtar cpio gcc
```

Then the same three commands as for [Debian](#debian-ubuntu-mint).

## Arch

```sh
sudo pacman -S qemu-desktop zenity e2fsprogs curl libarchive cpio gcc
```

Then the same three commands as for [Debian](#debian-ubuntu-mint).

## Other Linux

Install QEMU for x86 with its GTK window, and `mkfs.ext4`, `curl`, `bsdtar`, `cpio` and
`gcc`. With `zenity`, the app menu entry can ask how to start. You need to be allowed to use
`/dev/kvm`. Then use the same three commands as for [Debian](#debian-ubuntu-mint).

## Windows and macOS

This isn't for these. Use an Android emulator such as
[BlueStacks](https://www.bluestacks.com/), drop the `.apk` file into its window, and set the
keys or the gamepad in the emulator. Not tested here.

## On a phone

Copy the `.apk` file to an Android phone and open it there. Whether that works depends on the
phone, because the game is from 2017:

- **Android 13 or older:** should work. Android asks whether to allow apps from this source.
- **Android 14 or newer** refuses apps made for a version this old. From a computer it still
  works, with USB debugging turned on in the phone's developer options:
  `adb install --bypass-low-target-sdk-block block-tank-wars-3-5.apk`
- **Phones that only run 64-bit apps** can't play it at all, for example the Google Pixel 7
  and newer. The game has no 64-bit version.

The phone doesn't share its progress with the PC. On a phone, the game does have ads, and the
controls below don't exist; it is played by touch.

## Playing

| | Keyboard and mouse | Gamepad |
| --- | --- | --- |
| Drive | W, A, S, D or arrow keys | Left stick |
| Aim and shoot | Left click; hold the right button or Space to keep shooting at the cursor | Right stick: shoots where you push it |
| Shoot ahead | | Right trigger or shoulder button |
| Menus | Mouse | Cross moves a cursor, A (the lowest button) presses |
| Pause, back | Escape | Start or B |
| Full screen or window | Ctrl + Alt + F | |
| Save and quit | Ctrl + Q, or close the window | Hold Start and Select for a second |

You can plug in or switch on a gamepad at any time, with a cable or Bluetooth. Any that Linux
knows as a gamepad should work.

**Leave the game with one of the ways above**, or with *Exit* in its own menu. That is when it
saves your progress. The window disappears at once, and the machine turns itself off three
seconds later.

**Full screen or a small window:** the game asks when it starts. The window is about as large
as a phone, and you can make it larger or smaller. To skip the question, right-click the game in the
app menu, or run `block-tank-wars play` or `block-tank-wars window`. The picture always has the 16:9
shape of a phone's screen; on other screens it has black bars.

**The game opens in a second or two**, because Android has already been started: after each
game, that is done for the next one, in the background. It takes about half a minute and keeps
the processor busy. If you start the game in that time, it opens as soon as this is finished.
The same half minute is needed before the game opens after an update of QEMU or Linux.

Leave *Options → Control type* at its first setting; the second one, with two joysticks on the
screen, doesn't fit the controls here. *Online game* doesn't work.

All commands:

```
block-tank-wars                  start the game; asks whether to use full screen or a window
block-tank-wars play             start it in full screen
block-tank-wars window [SIZE]    start it in a window, 960x540 if you don't say how large
block-tank-wars install [FILE]   set everything up from block-tank-wars-3-5.apk
block-tank-wars menu             add the game to the app menu (not needed on NixOS)
block-tank-wars prepare          get the next start ready; happens by itself after each game
block-tank-wars status           show what is installed where
```

Your progress is in the file `android.img` in `~/.local/share/block-tank-wars`. To move it to
another PC, copy that file while the game isn't running. To remove everything, delete that
folder and, if you used `menu`, also `~/.local/share/applications/block-tank-wars.desktop` and
`~/.local/share/icons/hicolor/256x256/apps/block-tank-wars.png`.

These can be set before starting it:

- `BLOCKTANKWARS_WINDOW=960x540`: start in a window of this size if nothing else is said.
- `BLOCKTANKWARS_SIZE=960x540`: a coarser picture, if it isn't smooth; the default is 1280x720. The
  game shows its frames per second at the top right.
- `BLOCKTANKWARS_QUICKSTART=0`: don't prepare the next start. That saves 1 GB of disk space and
  the work after each game, but you see Android starting for half a minute.
- `BLOCKTANKWARS_DIR`: another folder for the game and your progress.

## How it works

**The machine** is [Android-x86](https://www.android-x86.org/) 7.1, the last version for 32-bit
processors; the game only has 32-bit code. It starts from the original image, which is never
written to. `android/build.sh` adds a few small files to its initrd, the first thing Linux loads:

- `hook.sh` and `init.btw.rc` hook the others into Android's own start.
- `run.sh` installs the game, the first time, and turns off everything the game doesn't need,
  such as the Play Store and all Google services. After that it starts the game, waits until it
  is closed, and turns the machine off.
- `controls` (from `controls.c`) are the controls.

**The quick start.** After each game, the script starts the machine once more, without a window,
and looks at its screen until the game's menu is there. It then freezes the machine and has QEMU
save all of its memory to the file `ready` (1 GB). The next game goes on from that moment, which
only takes as long as reading the file. Each file is used once, since your progress changes
the machine's disk, and it only fits the same versions of QEMU and Linux on the same PC. If
there is no file that fits, the script makes one first.

**The window** is QEMU's own. `window.c` is loaded into QEMU to change a few things about it: the
button that closes it leaves the game properly, it is hidden while the machine saves and turns
itself off, and the picture isn't stretched.

**The controls.** The game only knows a touchscreen: a round joystick at the bottom left, and a
tap where to shoot. `controls.c` takes over the machine's keyboard and mouse and pretends to be
a touchscreen with several fingers. One finger holds the joystick, another one taps the target.
That is easy to aim, because the camera always looks straight at your tank: it is exactly in
the middle of the screen, so pushing the right stick up means tapping above the middle.

**The gamepad** is read outside of the machine by `gamepad.c`, which sends the position of its
sticks and buttons in over a serial line. While the game runs, no other program sees it.

Tested in December 2026 on NixOS, Debian 13, Fedora 43 and Arch. The gamepad was a simulated
one, on NixOS.

## If something doesn't work

- **"this needs /dev/kvm":** turn on virtualization in the BIOS or UEFI. If it is on, add
  yourself to the group `kvm` and log out and back in.
- **It never opens at once:** run `block-tank-wars prepare`; if that fails, it says where to
  look. It needs QEMU 8.2 or newer, and 1 GB of free disk space.
- **It isn't smooth:** see `BLOCKTANKWARS_SIZE` above, and close other programs that keep the
  processor busy.
- **The gamepad does nothing:** press a button after connecting it. It has to show up as a
  gamepad in Linux; Steam can keep some for itself, so close Steam and try again.

## Licenses

- The script, the small programs, the Nix files and this text: [MIT](LICENSE).
- *Block Tank Wars* and its pictures, including `icon.png`: © Cube Software. This project has
  nothing to do with them. Please don't upload the game here or ask for it in the issues.
- Android-x86 is free software with parts by Google that aren't. It is not included; it is
  downloaded from the project's own page on SourceForge.

`./make-zip block-tank-wars-3-5.apk` packs this project together with the game into a zip in
`dist/`, for your own computers (needs `zip`).
