clc;
clear;
clear all;

%% Parametrii stiuti(datasheet)

%% Parametri Motor Pololu #4863 (20.4:1 Metal Gearmotor 25D MP 12V)

% 1. Specificații generale
ratedVoltage = 12;           % [V] Tensiunea nominală de alimentare
itemNumber = 4863;           % Pololu Item #
motorType = 'Medium-Power';  % Tipul motorului
nominalGearRatio = 20.4;     % Raport de transmisie nominal
exactGearRatio = 20.408;     

% 2. Caracteristici no-load (fără sarcină)
noLoadSpeed_rpm_typical = 380;   % [RPM] Viteză la liber ±20% 
noLoadCurrent_A_table = 0.330;   % [A] Curent la liber, tipic din tabel (330 mA) 
% Observație din grafic: no-load current ~0.085
noLoadCurrent_A_graph = 0.085;   % [A] Curent la liber observat în grafic 

% 3. Performanță la punctul de eficiență maximă
maxEff_torque_kgmm = 4.3;        % [kg·mm] Cuplu la eficiență maximă 
maxEff_speed_rpm = 330;          % [RPM] Viteză la eficiență maximă 
maxEff_current_A = 0.28;         % [A] Curent la eficiență maximă 
maxEff_output_W = 1.5;           % [W] Putere utilă la eficiență maximă 
maxEff_percent = 43;             % [%] Randament la punctul de eficiență maximă 

% 4. Performanță la puterea maximă
maxPower_torque_kgmm = 16;       % [kg·mm] Cuplu la putere maximă 
maxPower_speed_rpm = 190;        % [RPM] Viteză la putere maximă 
maxPower_current_A = 0.91;        % [A] Curent la putere maximă 
maxPower_output_W = 3.1;         % [W] Putere utilă maximă 
maxPower_efficiency_percent = 28; % [%] Randament la puterea maximă 

% 5. Extrapolare stall (teoretică)
stallTorque_kgmm = 32;           % [kg·mm] Cuplu de stall extrapolat 
stallCurrent_A = 1.8;            % [A] Curent de stall extrapolat 

% 6. Date motor de bază (fără gearbox)
baseMotor_maxPower_W = 3.5;      % [W] Puterea maximă a motorului fără cutoff gearbox 
baseMotor_stallCurrent_A = 1.8;  % [A] Curent stall specificat la 12 V pentru MP 12V 

% 7. Encoder 
encoderCPR_motor = 48;  % [counts per rev] Rezoluție pe arborele motorului
% Pentru arborele de ieșire al gearbox-ului:
encoderCPR_output = encoderCPR_motor * exactGearRatio; % [counts/rev ieșire gearbox] ≈ 48 * 20.408

% 8. Alte date hardware/de conectivitate 
encoderSupplyVoltage_min = 3.5;   % [V] Minim tensiune Hall sensor 
encoderSupplyVoltage_max = 20;    % [V] Maxim tensiune Hall sensor 
encoderSupplyCurrent_max_mA = 10; % [mA] Consum maxim Hall sensor 

% 9. Rezumat variabile utile într-un singur struct
motor4863.ratedVoltage = ratedVoltage;
motor4863.itemNumber = itemNumber;
motor4863.motorType = motorType;
motor4863.nominalGearRatio = nominalGearRatio;
motor4863.exactGearRatio = exactGearRatio;
motor4863.noLoadSpeed_rpm_typical = noLoadSpeed_rpm_typical;
motor4863.noLoadCurrent_A_table = noLoadCurrent_A_table;
motor4863.noLoadCurrent_A_graph = noLoadCurrent_A_graph;
motor4863.maxEff_torque_kgmm = maxEff_torque_kgmm;
motor4863.maxEff_speed_rpm = maxEff_speed_rpm;
motor4863.maxEff_current_A = maxEff_current_A;
motor4863.maxEff_output_W = maxEff_output_W;
motor4863.maxEff_percent = maxEff_percent;
motor4863.maxPower_torque_kgmm = maxPower_torque_kgmm;
motor4863.maxPower_speed_rpm = maxPower_speed_rpm;
motor4863.maxPower_current_A = maxPower_current_A;
motor4863.maxPower_output_W = maxPower_output_W;
motor4863.maxPower_efficiency_percent = maxPower_efficiency_percent;
motor4863.stallTorque_kgmm = stallTorque_kgmm;
motor4863.stallCurrent_A = stallCurrent_A;
motor4863.baseMotor_maxPower_W = baseMotor_maxPower_W;
motor4863.baseMotor_stallCurrent_A = baseMotor_stallCurrent_A;
motor4863.encoderCPR_motor = encoderCPR_motor;
motor4863.encoderCPR_output = encoderCPR_output;
motor4863.encoderSupplyVoltage_min = encoderSupplyVoltage_min;
motor4863.encoderSupplyVoltage_max = encoderSupplyVoltage_max;
motor4863.encoderSupplyCurrent_max_mA = encoderSupplyCurrent_max_mA;

%% Afișare sumar în MATLAB 
disp('Parametri Motor Pololu #4863 (20.4:1 Metal Gearmotor 25D MP 12V):');
disp(motor4863);

%% Calcul constante motor Pololu #4863 (20.4:1 Metal Gearmotor 25D MP 12V)

% Datele de intrare din document:
V_nom = 12;                  % [V] Tensiunea nominală
% Din tabelul de performanță:
noLoadSpeed_rpm = 380;       % [RPM] Viteză la liber tipică ±20% 
noLoadCurrent_A = 0.33;      % [A] Curent la liber tipic (330 mA) 
stallCurrent_A = 1.8;        % [A] Curent de stall extrapolat 
stallTorque_kgmm = 32;       % [kg·mm] Cuplu de stall extrapolat 

% 1. Rezistența armăturii Ra [Ω]
Ra = V_nom / stallCurrent_A;  % [Ohm]

% 2. Constanta electrică Ke [V·s/rad]
%   Model: la turație de liber, forța de frecare internă dă un mic curent I0, 
%   astfel electromotoarea de contracurent (back-EMF) este: E = V_nom - I0 * Ra.
%   E = Ke * ω_noLoad  => Ke = (V_nom - I0*Ra) / ω_noLoad.
omega_noLoad = noLoadSpeed_rpm * 2*pi/60;  % [rad/s]
Ke = (V_nom - noLoadCurrent_A * Ra) / omega_noLoad;  % [V·s/rad]

% 3. Constanta de cuplu Kt [Nm/A]
%   În sisteme SI pentru motoare DC, Kt [Nm/A] = Ke [V·s/rad] (aceleași unități),
%   presupunând pierderi neliniare mici. 
Kt = Ke;  % [Nm/A]

% 4. Constanta de frecare vâscoasă B [N·m·s]
%   Frecarea vâscoasă internă se poate aproxima din echilibrul la turație liberă:
%   la turație de liber, cuplul electromagnetic dezvoltat T = Kt * I0 este egal cu cuplul de frecare:
%     T_frecare = B * ω_noLoad.
%   => B = (Kt * noLoadCurrent_A) / omega_noLoad.
B = (Kt * noLoadCurrent_A) / omega_noLoad;  % [N·m·s]


%% provizoriu 
La = 0.013;     % Armature inductance [H] 
J = 1.006e-6;        % Rotor inertia [kg⋅m^2] 
%%


% Afișare rezultate:
disp('--- Parametri calculați pentru Motor Pololu #4863 (20.4:1 MP 12V) ---');
fprintf('Ra = %.4f Ohm\n', Ra);
fprintf('Ke = %.4f V*s/rad\n', Ke);
fprintf('Kt = %.4f N*m/A\n', Kt);
fprintf('B  = %.4e N*m*s\n', B);
fprintf('La = %.4e H\n', La);
fprintf('J  = %.4e kg*m^2\n', J);



% Pentru utilizare ulterioară, poți grupa rezultatele într-un struct:
motor4863_const.Ke = Ke;
motor4863_const.Kt = Kt;
motor4863_const.Ra = Ra;
motor4863_const.B  = B;
motor4863_const.La = La;
motor4863_const.J  = J;


%% ss

Am = [ 0      1      0;
      0    -B/J    Kt/J;
      0   -Kt/La  -Ra/La];

Bm = [  0;
       0;
      1/La];

Cm = [1 0 0];

Dm = 0;
%% tf

%G(s) = Kt / (La*J*s^3 + (Ra*J + La*b)*s^2 + (Ra*b + Ke*Kt)*s);

a3 = La * J;                    
a2 = Ra * J + La * B;              
a1 = Ra * B + Ke * Kt;            
a0 = 0;                           

num = Kt;
den = [a3 a2 a1 a0];

G_motor = tf(num, den);
disp('Motor Transfer Function:')
G_motor

%% discretizare zoh

Ts = 0.05; 
G_motor_d = c2d(G_motor, Ts); 

disp('Discretized Plant:')
G_motor_d

%% ss

sys_ss = ss(G_motor_d); 
%%  mpc controler/ first mpc object

p = 20; % orizontul de predictie
m = 5;  % orizont controlat

mpcobj_1 = mpc(sys_ss, Ts, p, m);

% Set weights 
mpcobj_1.Weights.ManipulatedVariables = 0.1;      % Penalizare control efort
mpcobj_1.Weights.ManipulatedVariablesRate = 0.5;  % Penalizare schimbari rapide
mpcobj_1.Weights.OutputVariables = 1;             % Penalizare output error

%variabile manipulate
mpcobj_1.MV.Min = -12;  
mpcobj_1.MV.Max = 12;   

%pozitia maxima minima
mpcobj_1.OV.Min = -pi*2;
mpcobj_1.OV.Max = pi*2;

maxim = 2*pi;
minim = -2*pi;

disp('MPC Controller Ready!')

%%  simulare in bucla inchisa

Tstop = 5; 
r = pi/2;  


sim_opts = mpcsimopt(mpcobj_1);
sim_opts.PlantInitialState = [0, 0, 0];

[y, t, u] = sim(mpcobj_1, Tstop/Ts, r, sim_opts);

%% rezultate

figure;
subplot(2,1,1)
plot(t, y, 'LineWidth', 2);
grid on;
xlabel('Time (s)');
ylabel('Position (rad)');
title('Motor Position');
ylim([-10 10]);

subplot(2,1,2)
stairs(t, u, 'LineWidth', 2);
grid on;
xlabel('Time (s)');
ylabel('Control Input (Voltage)');
title('Control Signal (Voltage)');
ylim([-15 15]);

%%  mpc controler/ second mpc object

p = 20; % orizontul de predictie
m = 5;  % orizont controlat

mpcobj_2 = mpc(sys_ss, Ts, p, m);

% Set weights 
mpcobj_2.Weights.ManipulatedVariables = 0.1;      % Penalizare control efort
mpcobj_2.Weights.ManipulatedVariablesRate = 0.5;  % Penalizare schimbari rapide
mpcobj_2.Weights.OutputVariables = 1;             % Penalizare output error

disp('MPC Controller Ready!')

%% 4. The bandwidth for tuning (rad/s)
wb = 10; 

%% 5. PID‐tune for each controller type
[C_P,   infoP]  = pidtune(G_motor, 'P',   wb);
[C_PI,  infoPI] = pidtune(G_motor, 'PI',  wb);
[C_PD,  infoPD] = pidtune(G_motor, 'PD',  wb);
[C_PID, infoPID]= pidtune(G_motor, 'PID', wb);

%% 6. Display the controller gains
disp('Tuned Controllers:')
fprintf(' P only:    Kp = %.3f\n',   C_P.Kp);
fprintf(' PI:        Kp = %.3f, Ki = %.3f\n', C_PI.Kp, C_PI.Ki);
fprintf(' PD:        Kp = %.3f, Kd = %.3f\n', C_PD.Kp, C_PD.Kd);
fprintf(' PID:       Kp = %.3f, Ki = %.3f, Kd = %.3f\n', C_PID.Kp, C_PID.Ki, C_PID.Kd);

%% 7. Compare closed‐loop step responses
T = feedback(C_P*G_motor,1);
TI = feedback(C_PI*G_motor,1);
TD = feedback(C_PD*G_motor,1);
TPID = feedback(C_PID*G_motor,1);

t = 0:0.01:2;
figure;
step(T, t); hold on;
step(TI, t);
step(TD, t);
step(TPID, t);
grid on;
legend('P', 'PI', 'PD', 'PID');
title('Closed‐Loop Position Step Responses');
xlabel('Time (s)'); ylabel('Position (rad)');

%%   Acest code se ruleaza dupa extragerea datelor din simulink     
%    Identificare sistem

load("Viteza_80.mat")

%%
Ts = 0.05;
Y = data{1}.Values.Data;
U = data{2}.Values.Data;

Y = Y(:);
Y = double(Y);

data_id = iddata(Y, U, Ts);
my_arx = arx(data_id, [1,1,1]);

figure;
resid(my_arx, data_id)
figure;
compare(my_arx, data_id);

F1 = series (my_arx, c2d(tf( 1 , [1 , 0]),Ts));  

%% ss

sys_ss_irl1 = ss(F1); 
%%  mpc controler / third mpc object

p = 20; % orizontul de predictie
m = 5;  % orizont controlat
Ts = 0.05;
mpcobj_3 = mpc(sys_ss_irl1, Ts, p, m);

% Set weights 
mpcobj_3.Weights.ManipulatedVariables = 0.1;      % Penalizare control efort
mpcobj_3.Weights.ManipulatedVariablesRate = 0.5;  % Penalizare schimbari rapide
mpcobj_3.Weights.OutputVariables = 1;             % Penalizare output error

disp('MPC Controller Ready!')
