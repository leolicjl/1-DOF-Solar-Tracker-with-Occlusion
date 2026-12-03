%1-DOF Solar Tracker - Continuous-Time Modeling & Analysis
%Leo Li - A01412091
%Nov 24, 2026
%solartracker.m

%% System Parameters
Ra = 6.0;       % Measured armature resistance (Ohms) 6V / 1A
Kt = 0.31392;      % Effective torque constant (N*m/A) 
Ke = 0.93;      % Effective back-EMF constant (V*s/rad) 6V / 6.28 rad/s
J  = 5e-6;      % Total rotational inertia (kg*m^2) for 10g panel + light amount
b  = 1e-4;      % Viscous friction coefficient (N*m*s/rad) -assumed
Ks = 1.5;       % Linearized LDR sensor gain (V/rad)

% Lumped constants from your derivation
K_eff = Kt / Ra;
B_eff = b + (Kt * Ke) / Ra;

%% Open-Loop Motor Transfer Function G(s) = Theta_p(s) / Va(s)
s = tf('s');
G = K_eff / (s * (J*s + B_eff));

disp('Open-Loop Motor Transfer Function G(s):');
G;

%% Closed-Loop Analysis for Different Controller Gains (Kc)
Kc_values = [0.5 2.0 5.0 50 100];
colors = {'b', 'g', 'r', 'c', 'm', 'y'};
t = 0:0.001:1.5; % Simulation time (1.5 seconds)

figure('Name', 'Closed-Loop Step Response');
clf;
hold on; 
grid on;

fprintf('\n--- Closed-Loop Performance Summary ---\n');
for i = 1:length(Kc_values)
    Kc = Kc_values(i);

    % Closed-loop transfer function T(s) = Theta_p(s) / Theta_s(s)
    T = feedback(Kc * Ks * G, 1);

    % Plot Step Response
    figure(1);
    [y, t_out] = step(T, t);
    plot(t_out, y, colors{i}, 'LineWidth', 1.8, ...
        'DisplayName', sprintf('K_c = %.1f', Kc));

    % Extract metrics
    info = stepinfo(T);
    ss_error = abs(1 - dcgain(T)); % Steady-state error for unit step

    fprintf('Kc = %.1f | Settling Time: %.3f s | Overshoot: %.2f%% | SS Error: %.4f\n', ...
        Kc, info.SettlingTime, info.Overshoot, ss_error);
end

% Format Step Response Plot
figure(1);
yline(1, 'k--', 'Target (\theta_s = 1 rad)', 'LineWidth', 1.2);
title('Closed-Loop Step Response for Varying Controller Gain K_c');
xlabel('Time (seconds)');
ylabel('Panel Angle \theta_p (rad)');
legend('Location', 'southeast');

%For simulink
Kc = 5.0;

% Load experimental CSV logged from Elegoo Nano
data = readmatrix('tracker_data.csv');

t_s      = (data(:, 1) - data(1, 1)) / 1000; % Time in seconds from test start
L        = data(:, 2);
R        = data(:, 3);
err      = data(:, 4);
sumLight = data(:, 5);
slope    = data(:, 6);
holdFlag = data(:, 7);
pwm      = data(:, 8);

figure('Name', 'Experimental 1-DOF Solar Tracker Response');

subplot(2, 1, 1);
plot(t_s, err, 'LineWidth', 1.5); hold on;
yline(90, '--r', '+Deadband');
yline(-90, '--r', '-Deadband');
grid on;
xlabel('Time (s)');
ylabel('Error (ADC counts)');
title('Experimental Tracking Error vs. Time');

subplot(2, 1, 2);
yyaxis left;
plot(t_s, sumLight, 'LineWidth', 1.5); hold on;
plot(t_s, slope, 'LineWidth', 1.2);
ylabel('Sum Light / Slope (ADC)');
legend('sumLight (L + R)', 'slope (\Delta Sum)', 'Location', 'best');

yyaxis right;
stairs(t_s, holdFlag, 'LineWidth', 1.5);
ylim([-0.2, 1.3]);
ylabel('Occlusion Hold (1 = Active)');
grid on;
xlabel('Time (s)');
title('Combined Light, Slope, and Occlusion Hold');

