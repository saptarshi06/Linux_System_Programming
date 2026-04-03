CPEE – Multi-Tiered Communication Policy Enforcement Engine (C++)

The scope of the project is to develop a security-oriented traffic management framework. Authorized nodes can deploy communication policies to allow or interdict inbound session requests. The controller enforces deployed policies and provides diagnostic logging for auditability. The system supports multiple concurrent node connections using an epoll-based server design.

Authors

CPEE_Group_3

Requirements:

-The framework shall support a centralized Controller and multiple Node clients.
-The Controller shall accept multiple node connections simultaneously using an event-driven epoll server.
-Nodes shall be able to register themselves with the Controller.
-The Controller shall maintain persistence of registered nodes using an external file database.
-The Controller shall maintain persistence of deployed policies using an external file database.
-Each node shall be able to deploy a Comprehensive Policy which blocks all inbound session requests.
-Each node shall be able to deploy a Granular Policy which blocks only selected node IDs.
-The system shall prevent redundant policy deployment (cannot redeploy when a policy is already active).
-A node shall be able to retract (deactivate) its active policy.
-Nodes shall be able to query the current policy status.
-The system shall support session request validation:
	-allow when no policy exists
	-reject based on deployed policy
-The system shall reject invalid session requests such as self-connection attempts.
-The framework shall generate diagnostic logs with at least 4 levels(FATAL,INFO,WARNING,DEBUG)
-The Controller shall generate an audit log file for all important events such as:
	-registration
	-policy deployment/retraction
	-session allowed/rejected

To Build the Project:

A. Open a terminal in the project root folder.
B. Compile using Makefile:
	$make clean
	$make

This will generate:
	-bin/controller_app
	-bin/node_app

To Run the Project:

A. Open two separate terminals.

1) Run the Controller (Server)
Terminal 1:
	$./bin/controller_app

2) Run the Node Client
Terminal 2:
	$./bin/node_app
