
# SonoBus

SonoBus is an easy to use application for streaming high-quality, low-latency peer-to-peer audio between devices over the internet or a local network.

Simply choose a unique group name (with optional password), and instantly connect multiple people together to make music, remote sessions, podcasts, etc. Easily record the audio from everyone, as well as playback any audio content to the whole group.

Connects multiple users together to send and receive audio among all in a group, with fine-grained control over latency, quality and overall mix. Includes optional input compression, noise gate, and EQ effects, along with a master reverb. All settings are dynamic, network statistics are clearly visible.

Works as a standalone application on macOS, Windows, iOS, and Linux, and as an audio plugin (AU, VST) on macOS and Windows. Use it on your desktop or in your DAW, or on your mobile device.

Easy to setup and use, yet still provides all the details that audio nerds want to see. Audio quality can be instantly adjusted from full uncompressed PCM (16, 24, or 32 bit) or with various compressed bitrates (16-256 kbps per channel) using the low-latency Opus codec, and you can do this independently for any of the users you are connected with in a group.


<img src="https://sonobus.net/assets/images/sonobus_screenshot.png" width="871" />

**IMPORTANT TIPS**

SonoBus does not use any echo cancellation, or automatic noise
reduction in order to maintain the highest audio quality. As a result, if you have a live microphone signal you will need to also use headphones to prevent echos and/or feedback.

For best results, and to achieve the lowest latencies, connect your computer with wired ethernet to your router if you can. Although it will work with WiFi, the added network jitter and packet loss will require you to use a bigger safety buffer to maintain a quality audio signal, which results in higher latencies.

SonoBus does NOT currently use any encryption for the data
communication, so while it is unlikely that it will be
intercepted, please keep that in mind. All audio is sent directly between users peer-to-peer, the connection server is only used so that the users in a group can find each other.



# Accessibility improvements in this fork

This fork adds screen reader and keyboard support that upstream SonoBus does
not have yet. It is a work in progress and testing is very welcome, especially
from people who use a screen reader every day. If something here used to work
and now does not, that is worth reporting too.

1. **The app speaks from the moment it opens.** Tab straight after launching,
   without clicking anything first. You should hear the Connect button.
2. **Nothing unnamed in the tab order.** Tab all the way round the main window,
   the Settings dialog and the Connect dialog. Every stop should say what it is.
3. **Comboboxes behave like comboboxes.** On any dropdown, try the arrow keys
   with it closed, then Alt+Down to open it, and arrow through the choices.
4. **Buttons take Space as well as Enter**, and report their state when you
   toggle them. Try the mute and record buttons.
5. **Radio groups are one tab stop.** In Settings, tab to the row of tabs and
   move along it with the arrows.
6. **Lists read properly.** The channel lists in Settings, Audio, and the
   public groups list in the Connect dialog. Arrow through them, and use Space
   to check and uncheck channels.
7. **Sliders have proper keyboard control.** Arrows for small steps, Page Up and
   Down for bigger ones, Home and End for the ends, and Return to type an exact
   value.
8. **Editing text announces properly**, including the character you delete with
   Backspace, which was silent before.
9. **The menu bar works from the keyboard.** Press Alt, move along with the
   arrows, open a menu with Return or Down. Disabled items are announced now
   rather than skipped over silently.
10. **Shortcuts say what they did.** Ctrl+M, Ctrl+R, Ctrl+G and so on. Each
    button's help text also names its shortcut.

Most of these are fixes in JUCE, the framework SonoBus is built on, so they may
turn up in other JUCE applications in time.

# Installing

## Windows and Mac
There are binary releases for macOS and Windows available at [sonobus.net](https://sonobus.net) or in the releases of this repository on GitHub.

## Linux

There are packages available for Debian-based Linux distributions as well as a Snap package. See installation instructions at [sonobus.net/linux.html](https://sonobus.net/linux.html).

Or if you prefer, you can build it yourself following the [build instructions](#on-linux) below.

# Building

The original GitHub repository for this project is at
[github.com/sonosaurus/sonobus](https://github.com/sonosaurus/sonobus).

To build from source on macOS and Windows, all of the dependencies are a part of this GIT repository, including prebuilt Opus libraries. 
The build now uses [CMake](https://cmake.org) 3.15 or above on macOS, Windows, and Linux platforms, see
details below.

### On macOS

Make sure you have [CMake](https://cmake.org) >= 3.15 and XCode. Then run:
```
./setupcmake.sh
./buildcmake.sh
``` 
The resulting application and plugins will end up under `build/SonoBus_artefacts/Release`
when the build completes. If you would rather have an Xcode project to look
at, use `./setupcmakexcode.sh` instead and use the Xcode project that gets
produced at `buildXcode/SonoBus.xcodeproj`.

### On Windows

You will need [CMake](https://cmake.org) >= 3.15, and  Visual Studio 2022
installed. You'll also need Cygwin installed if you want to use the scripts
below, but you can also use CMake in other ways if you prefer.

The build has `JUCE_ASIO` enabled, so it also needs the Steinberg ASIO SDK
unpacked next to this repository, such that `../asiosdk/common/iasiodrv.h`
exists. Download it from
[steinberg.net](https://www.steinberg.net/developers/) and rename the
unpacked versioned folder to `asiosdk`. Without it the build fails with
`error C1083: Cannot open include file: 'iasiodrv.h'`.

```
./setupcmakewin.sh
./buildcmake.sh
``` 

`setupcmakewin.sh` generates a Visual Studio 2022 project. For another
version, set `VS_GENERATOR`, eg.
`VS_GENERATOR="Visual Studio 16 2019" ./setupcmakewin.sh`.

The resulting application and plugins will end up under `build/SonoBus_artefacts/Release`
when the build completes. The MSVC project/solution can be found in
build/SonoBus_artefacts as well after the cmake setup step.


### On Linux

The first thing to do in a terminal is go to the Linux directory:

    cd linux

And read the [BUILDING.md](linux/BUILDING.md) file for
further instructions.


# License and 3rd Party Software

SonoBus was written by Jesse Chappell, and it is licensed under the GPLv3, the full license text is in the LICENSE file. Some of the dependencies have their own more permissive licenses.

It is built using JUCE 6 (slightly modified on a public fork), and AOO (Audio over OSC), which also uses the Opus codec. I'm using the very handy tool `git-subrepo` to include the source code for my forks of those software libraries in this repository.


My github forks of these that are referenced via `git-subrepo` in this repository are:

> https://github.com/essej/JUCE  in the sono6good branch.

> https://github.com/essej/aoo.git   in the sono branch.


If you want to run your own connection server instead of using the default
one at aoo.sonobus.net, you can build the headless aooserver code at

> https://github.com/essej/aooserver

The standalone SonoBus application also provides a connection server internally,
which you can connect to on port 10999, or port forward TCP/UDP 10999 from your internet
router to the machine you are running it on.


# Thanks

Thanks for everyone involved in testing, especially to Christof Ressi for
the AOO library.

### Software development credits:

- For designing and implementing the Soundboard feature:
    - Sten Wessel
    - Hannah Schellekens

### Documentation credits:
 - Michael Eskin
 - Tony Becker

### Translation credits:
 - RelationLife (Taewook Yang)
 
