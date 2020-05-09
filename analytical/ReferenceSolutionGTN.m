clear;clc;

%% Gurson model
% Axisymmetric loading conditions: T = 1,3
% No hardening
% Parameters: Initial porosity f = 0.001, E = 200GPa,, nu=0.3, R0 = 150MPa

q1 = 1.;
q2 = 1.;
q3 = 1.;
f0 = 0.001;
R0 = 150e6;
nu = 0.3;
E = 2e11;

T = 0.4;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3),[0 1],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3);
    stress(i,1) = R0*tmp(1);
    stress(i,2) = R0*T*tmp(1);
    y(i,1) = y(i,1) + ((1+nu)/E)*stress(i,1) - (nu/E)*(stress(i,1)+2*stress(i,2));
    y(i,2) = y(i,2) + ((1+nu)/E)*stress(i,2) - (nu/E)*(stress(i,1)+2*stress(i,2));    
end

exx = y(:,1);
eyy = y(:,2);
f = y(:,3);
sxx = stress(:,1);
syy = stress(:,2);
T = table(exx,eyy,f,sxx,syy);
writetable(T,'RefSolGursonTriax1','Delimiter','\t');

T = 0.7273;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3),[0 1],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3);
    stress(i,1) = R0*tmp(1);
    stress(i,2) = R0*T*tmp(1);
    y(i,1) = y(i,1) + ((1+nu)/E)*stress(i,1) - (nu/E)*(stress(i,1)+2*stress(i,2));
    y(i,2) = y(i,2) + ((1+nu)/E)*stress(i,2) - (nu/E)*(stress(i,1)+2*stress(i,2));    
end

exx = y(:,1);
eyy = y(:,2);
f = y(:,3);
sxx = stress(:,1);
syy = stress(:,2);
T = table(exx,eyy,f,sxx,syy);
writetable(T,'RefSolGursonTriax3','Delimiter','\t');