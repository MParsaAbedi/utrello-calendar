# UTrello — Calendar and Task Planner

UTrello is a browser-based planner built in C++20 for the University of Tehran's Advanced Programming course. It brings personal tasks, recurring events, and shared-event invitations into a single application with a Persian (Solar Hijri) date picker.

![UTrello home screen with Event, Task, and Report controls](docs/screenshots/overview.png)

| Calendar date picker | Add a task |
| --- | --- |
| ![Persian calendar with month navigation and date selection](docs/screenshots/calendar.png) | ![Task form with date, time, title, and description](docs/screenshots/add-task.png) |

## Features

- Create, edit, and delete tasks with a date, time, title, and optional description.
- Schedule one-time or recurring events and use the Persian date picker.
- Send shared-event requests and accept or reject invitations.
- Generate a report for a selected date range.

## Build and run

Use Linux or WSL with **GCC (C++20)** and **GNU Make**. From the repository root:

```sh
make
./UTrello
```

Open [http://127.0.0.1:5000](http://127.0.0.1:5000), select **Sign Up**, and open **Task** or **Event** to create an entry. Run the executable from the repository root so it can find the HTML, CSS, and holiday data.

The executable accepts an optional port and holiday CSV path. The defaults are the same as in this command:

```sh
./UTrello 5000 csv/holidays.csv
```

## Project structure

| Path | Purpose |
| --- | --- |
| [`src/`](src/) | Domain models, scheduling rules, and HTTP request handlers |
| [`server/`](server/) and [`utils/`](utils/) | HTTP routing, request parsing, responses, and template support |
| [`static/`](static/) | HTML views, styles, and the Persian calendar widget |
| [`csv/`](csv/) | Holiday data read by the scheduler |

UTrello is a classroom prototype. Run it in a trusted local environment with demo credentials. Application state is kept in memory and resets when the server restarts.
