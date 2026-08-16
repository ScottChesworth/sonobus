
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



## Accessibility improvements in this fork

This fork aims to improve screen reader and keyboard support. All improvements will be offered to SonoBus upstream when screen reader users have confirmed they're working well.

1. Improved focus when the standalone app starts. It should land on the Connect button. Open the app and check that it does.
2. Tidied up tab orders on all screens. Tab all the way round the main window, the Settings dialog and the Connect dialog. Every control should speak relevant info and tell you about shortcuts wherever those exist. Please report any dead spots or feedback that could be clarified.
3. Made comboboxes behave like native controls on Windows. Try arrow keys when comboboxes are closed to scroll, also try Alt+Down to open and arrow through choices.
4. Buttons throughout all screens are pressable with Space as well as Enter, and all toggles should report their state now. If you find any I missed, please let me know where.
5. Radio groups feel native now: one tab stop for the group, and arrows to change the selection.
6. Improved how lists behave (both styles, single and multi-select). Try arrowing through the public or recent groups lists in the Connect dialog. Also try the channel selection lists in Settings, where arrows move and Space checks or unchecks a channel.
7. Sliders can be adjusted with more keystrokes. Try arrows for small steps, Page keys for bigger ones, Home and End for maximum/minimum values. Hitting Enter on a slider provides an edit field where you can type an exact value.
8. Editing text reports more reliably, especially reading characters or words you're removing with Backspace.
9. On Windows, added a properly accessible menu bar. Check that Alt focuses it, that arrows move along it, and that Return or Down opens a menu. Make sure that focus lands on the topmost menu item. Disabled menu items are selected and reported accurately instead of being skipped over silently. Shortcuts are reported automatically.
10. Made some shortcuts speak on the fly. Try Control+M, Control+R, Control+U and so on. When a shortcut toggles visibility (like Control+G to show the soundboard), focus is moved to the relevant area automatically, and put back if you hit the shortcut again or press Close.

If something mentioned here used to work better for you, that's worth reporting too.

Most of these are fixes in JUCE, the framework SonoBus is built on. Right now the fork uses an older vendored copy of JUCE, but I'm aiming to get some of this into JUCE core once I know it's solid.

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
 
