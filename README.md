# UTrello Calendar and Task Planner

A C++20 web application built for an Advanced Programming course at the University of Tehran. It models personal tasks, one-time and recurring events, and shared-event requests.

## Application design

- **Domain model.** Separate classes represent users, tasks and event types. The system layer coordinates scheduling, reporting and shared-event requests.
- **Web interface.** Browser forms submit to C++ request handlers. HTML views cover the calendar, tasks, events and reports.
- **Workflow.** A user can open a shared-event request, then confirm or reject an invitation through the event interface.

The course project uses a small HTTP framework. Its authentication is suitable for a local classroom demonstration. This write-up describes the application and its architecture.
