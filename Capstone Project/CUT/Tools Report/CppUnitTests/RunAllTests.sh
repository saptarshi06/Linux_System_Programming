#!/usr/bin/env bash
# Run from: CUT/Tools Report/CppUnitTests

echo "[1/10] PolicyTests"
g++ -std=c++17 -I"../../Code/src" "PolicyTests.cpp" -o "PolicyTests"
./PolicyTests

echo "[2/10] RegistryTests"
g++ -std=c++17 -I"../../Code/src" "RegistryTests.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "RegistryTests"
./RegistryTests

echo "[3/10] PolicyManagerTests"
g++ -std=c++17 -I"../../Code/src" "PolicyManagerTests.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "PolicyManagerTests"
./PolicyManagerTests

echo "[4/10] EnforcementEngineTests"
g++ -std=c++17 -I"../../Code/src" "EnforcementEngineTests.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "EnforcementEngineTests"
./EnforcementEngineTests

echo "[5/10] CentralControllerTests"
g++ -std=c++17 -I"../../Code/src" "CentralControllerTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "CentralControllerTests"
./CentralControllerTests

echo "[6/10] DiagnosticLoggerTests"
g++ -std=c++17 -I"../../Code/src" "DiagnosticLoggerTests.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" -o "DiagnosticLoggerTests"
./DiagnosticLoggerTests

echo "[7/10] NodeAgentTests"
g++ -std=c++17 -pthread -I"../../Code/src" "NodeAgentTests.cpp" -o "NodeAgentTests"
./NodeAgentTests

echo "[8/10] ConcurrentServerTests"
g++ -std=c++17 -pthread -I"../../Code/src" "ConcurrentServerTests.cpp" "../../Code/src/server/ConcurrentServer.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "ConcurrentServerTests"
./ConcurrentServerTests

echo "[9/10] IntegrationRainTests"
g++ -std=c++17 -I"../../Code/src" "IntegrationRainTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "IntegrationRainTests"
./IntegrationRainTests

echo "[10/10] IntegrationSunTests"
g++ -std=c++17 -I"../../Code/src" "IntegrationSunTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "IntegrationSunTests"
./IntegrationSunTests

echo "All tests completed."
