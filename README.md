# BloodConnect — Local Demo

**▶️ Live demo:** https://bloodconnect-82zz.onrender.com/

A responsive blood-donor management showcase built with **HTML, CSS, vanilla JavaScript and a C HTTP backend**. It has no database and requires no internet connection after compilation. Records are stored locally in `data/donors.dat` and `data/requests.dat`.

## Features
- Dashboard summary and blood-group distribution
- Donor directory with search and blood-group filter
- Add and remove donors
- Create blood requests and mark them fulfilled
- Simple network analytics
- Responsive white-and-red interface
- Preloaded fictional demo data

## Windows setup
1. Install **GCC (MinGW-w64)** and ensure `gcc` is available in PowerShell/Command Prompt PATH.
2. Extract this ZIP to a normal folder (not inside the ZIP).
3. Double-click `run.bat`.
4. Open **http://localhost:8080** in your browser.
5. Keep the terminal window open while using the app. Press Ctrl+C to stop.

If Windows Firewall asks, allow local/private network access. The application only needs local browser access.

## macOS / Linux
Install GCC, open a terminal in the extracted folder, run `chmod +x run_linux_mac.sh`, then `./run_linux_mac.sh`. Open http://localhost:8080.

## Reset demo data
Stop the server, delete `data/donors.dat` and `data/requests.dat`, then start it again. The included sample data is loaded on first run.

## Important
This is a **college/hackathon demonstration prototype**. All included records are fictional. It is not connected to hospitals, blood banks, emergency services, or real donor availability. Do not enter real patient or donor personal information. The lightweight C server is intended for local demonstration, not public internet deployment.

## Project structure
```
BloodConnect/
├── main.c
├── run.bat
├── run_linux_mac.sh
├── README.md
├── data/
│   ├── donors.dat
│   └── requests.dat
└── public/
    ├── index.html
    ├── css/style.css
    └── js/app.js
```


## Deploy online (Render)
1. Push the contents of this folder to a GitHub repository.
2. Sign in to https://render.com and choose **New → Blueprint**.
3. Connect your repository; Render reads `render.yaml` and creates the BloodConnect web service.
4. Deploy, wait for the build to finish, then open the `https://...onrender.com` URL shown on the service page.

Deployment notes: the C server reads Render's `PORT` environment variable. The free service may sleep when idle. Its filesystem is ephemeral, so changes to demo records can be lost after a restart or redeploy. This is a showcase prototype only: all bundled records are fictional; do not enter real patient/donor information or use it for medical/emergency decisions.
