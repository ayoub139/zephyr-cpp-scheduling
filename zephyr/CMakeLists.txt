# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
include($ENV{ZEPHYR_BASE}/cmake/app/boilerplate.cmake NO_POLICY_SCOPE)
project(PeriodicTasks)

target_include_directories(app PRIVATE ../inc)
target_sources(app PRIVATE ../src/main.cpp)
