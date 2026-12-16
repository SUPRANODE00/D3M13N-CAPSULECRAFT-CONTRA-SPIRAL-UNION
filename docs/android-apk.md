# Android APK path

The Avatar interface ships as a PWA (`manifest.webmanifest`, responsive
`avatar.html` with POV visor / follow / omni orb camera modes). To produce
`capsulecraft-android` APK/AAB: wrap the deployed Pages URL as a Trusted Web
Activity (Bubblewrap or Android Studio TWA template), package id to be chosen
by Erik, signing key generated and held by Erik only — never committed.
No APK binary is claimed in v1.0; this is the build path, tested when Erik
runs it. The APK talks to the local/hosted REST API only with endpoints Erik
configures; MQTT/IPFS stay UNAVAILABLE until tested live.
