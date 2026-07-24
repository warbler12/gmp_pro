% Code to plot simulation results from FourSwitchBuckBoost
%% Plot Description:
%
% The plot below shows the requested and measured voltage for the
% test and the input voltage in the circuit.

% Copyright 2017-2023 The MathWorks, Inc.

% Generate new simulation results if they don't exist or if they need to be updated
if ~exist('simlog_FourSwitchBuckBoost', 'var') || ...
        simlogNeedsUpdate(simlog_FourSwitchBuckBoost, 'FourSwitchBuckBoost') 
    sim('FourSwitchBuckBoost')
    % Model StopFcn callback adds a timestamp to the Simscape simulation data log
end

% Reuse figure if it exists, else create new figure
if ~exist('h1_FourSwitchBuckBoost', 'var') || ...
        ~isgraphics(h1_FourSwitchBuckBoost, 'figure')
    h1_FourSwitchBuckBoost = figure('Name', 'FourSwitchBuckBoost');
end
figure(h1_FourSwitchBuckBoost)
clf(h1_FourSwitchBuckBoost)

% Get simulation results
simlog_t = simlog_FourSwitchBuckBoost.Buck_Boost_Converter.p2.v.series.time;
simlog_Vout = simlog_FourSwitchBuckBoost.Sensing_Vout.Voltage_Sensor.V.series.values('V');
simlog_Vin = simlog_FourSwitchBuckBoost.Sensing_Vin.Voltage_Sensor.V.series.values('V');
simlog_vRef = logsout_FourSwitchBuckBoost.get('voltage_request');

% Plot results
simlog_handles(1) = subplot(2, 1, 1);
plot(simlog_t, simlog_Vout, 'LineWidth', 1)
hold on
plot(simlog_vRef.Values.Time, simlog_vRef.Values.Data, 'LineWidth', 1)
hold off
grid on
title('Output voltage')
ylabel('Voltage (V)')
legend({'Measured','Reference'},'Location','Best');

simlog_handles(2) = subplot(2, 1, 2);
plot(simlog_t, simlog_Vin, 'LineWidth', 1)
grid on
title('Input voltage')
ylabel('Voltage (V)')
xlabel('Time (s)')

linkaxes(simlog_handles, 'x')

% Remove temporary variables
clear simlog_t simlog_handles temp_colororder
clear simlog_vRef simlog_Vout simlog_Vin
