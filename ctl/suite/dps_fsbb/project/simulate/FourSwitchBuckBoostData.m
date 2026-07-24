%% Parameters for Four-Switch Buck-Boost Converter Control Example
% 
% This example shows how to control the output voltage of a four-switch 
% buck-boost converter. To adjust the duty cycle, the Control subsystem uses 
% a PI-based control algorithm. In both the boost and buck modes, one 
% switch controls the duty cycle, one is operated inversely and the other 
% two are kept in fix positions. The input voltage and the system load
% are considered constant throughout the simulation. The total simulation 
% time (t) is 0.25 seconds. At t = 0.15 seconds, the voltage
% reference changes and the system switches from buck mode to boost mode.

% Copyright 2017-2023 The MathWorks, Inc.

%% System Parameters
Vin = 50;     % Input voltage [V]
L   = 4e-4;   % Inductance    [H]
C   = 2.2e-4; % Capacitance   [F]
R   = 0;    % Capacitor effective series resistance [Ohm]

%% Control Parameters
Ts  = 1e-6; % Fundamental sample time            [s]
Tsc = 1e-4; % Sample time for inner control loop [s]

Kp  = 0.0008;  % Controller proportional gain
Ki  = 1.4;   % Controller integrator gain speed
