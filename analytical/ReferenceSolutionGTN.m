clear;clc;

%% GTN model
% Axisymmetric loading conditions: T = 1,3
% No hardening
% Parameters: Initial porosity f = 0.001, E = 200GPa, nu=0.3, R0 = 200MPa
% Coalescence porosity fc = 0.01, Failure porosity fr = 0.10

q1 = 2.;
q2 = 1.;
q3 = 4.;
fc = 0.01;
fr = 0.10;
f0 = 0.001;
R0 = 200;
nu = 0.3;
E = 2e5;

T = 0.4;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3,fc,fr),[0 0.5],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3,fc,fr);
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
writetable(T,'GTN_ref1','Delimiter','\t');

T = 0.7273;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3,fc,fr),[0 0.05],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3,fc,fr);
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
writetable(T,'GTN_ref2','Delimiter','\t');


%% Gurson model
% Axisymmetric loading conditions: T = 1,3
% No hardening
% Parameters: Initial porosity f = 0.001, E = 200GPa, nu=0.3, R0 = 200MPa

q1 = 1.;
q2 = 1.;
q3 = 1.;
fc = 2.;
fr = 4.;
f0 = 0.001;
R0 = 200;
nu = 0.3;
E = 2e5;

T = 0.4;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3,fc,fr),[0 2.5],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3,fc,fr);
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
writetable(T,'Gurson_ref1','Delimiter','\t');

T = 0.7273;
[t,y] = ode45(@(t,y)GTNAxiTriaxImp(t,y,T,q1,q2,q3,fc,fr),[0 0.5],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = GTNcriterionAxi(T,y(i,3),q1,q2,q3,fc,fr);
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
writetable(T,'Gurson_ref2','Delimiter','\t');

%% Rousselier model
% Axisymmetric loading conditions: T = 1,3
% No hardening
% Parameters: Initial porosity f = 0.001, E = 200GPa, nu=0.3, R0 = 200MPa

qr = 1.;
dr = 2.;
f0 = 0.001;
R0 = 200;
nu = 0.3;
E = 2e5;

T = 0.4;
[t,y] = ode45(@(t,y)RousselierAxiTriaxImp(t,y,T,qr,dr),[0 1.0],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = RousseliercriterionAxi(T,y(i,3),qr,dr);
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
writetable(T,'Rousselier_ref1','Delimiter','\t');

T = 0.7273;
[t,y] = ode45(@(t,y)RousselierAxiTriaxImp(t,y,T,qr,dr),[0 0.5],[0. 0. f0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    tmp = RousseliercriterionAxi(T,y(i,3),qr,dr);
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
writetable(T,'Rousselier_ref2','Delimiter','\t');


%% Thomason model
% Axisymmetric loading conditions: T = 1,3
% No hardening
% Parameters: Initial porosity f = 0.001, W0 = 1, lambda0 = 1, E = 200GPa, nu=0.3, R0 = 200MPa

W0 = 1.;
lambda0 = 1.;
f0 = 0.001;
R0 = 200;
nu = 0.3;
E = 2e5;

T = 0.4;
[t,y] = ode45(@(t,y)ThomasonAxiTriaxImp(t,y,T),[0 0.1],[0. 0. f0 W0 lambda0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    
    f = y(i,3);
    lambda = y(i,5);
    W = y(i,4);

    chi = ((6*f*lambda)/(pi*W))^(1/3);
    chim = 1/chi;
    cf = (1 - chi^2)*(0.1*((chim - 1)/W)^2 + 1.2*sqrt(chim));
    tmp = cf;
    
    stress(i,1) = R0*tmp(1);
    stress(i,2) = R0*T*tmp(1);
    y(i,1) = y(i,1) + ((1+nu)/E)*stress(i,1) - (nu/E)*(stress(i,1)+2*stress(i,2));
    y(i,2) = y(i,2) + ((1+nu)/E)*stress(i,2) - (nu/E)*(stress(i,1)+2*stress(i,2));    
end

exx = y(:,1);
eyy = y(:,2);
f = y(:,3);
W = y(:,4);
lambda = y(:,5);
sxx = stress(:,1);
syy = stress(:,2);
T = table(exx,eyy,f,sxx,syy,W,lambda);
writetable(T,'Thomason_ref1','Delimiter','\t');

T = 0.7273;
[t,y] = ode45(@(t,y)ThomasonAxiTriaxImp(t,y,T),[0 0.1],[0. 0. f0 W0 lambda0]);
stress = zeros(size(y,1),2);
for i=1:size(y,1)
    
    f = y(i,3);
    lambda = y(i,5);
    W = y(i,4);

    chi = ((6*f*lambda)/(pi*W))^(1/3);
    chim = 1/chi;
    cf = (1 - chi^2)*(0.1*((chim - 1)/W)^2 + 1.2*sqrt(chim));
    tmp = cf;
    
    stress(i,1) = R0*tmp(1);
    stress(i,2) = R0*T*tmp(1);
    y(i,1) = y(i,1) + ((1+nu)/E)*stress(i,1) - (nu/E)*(stress(i,1)+2*stress(i,2));
    y(i,2) = y(i,2) + ((1+nu)/E)*stress(i,2) - (nu/E)*(stress(i,1)+2*stress(i,2));    
end

exx = y(:,1);
eyy = y(:,2);
f = y(:,3);
W = y(:,4);
lambda = y(:,5);
sxx = stress(:,1);
syy = stress(:,2);
T = table(exx,eyy,f,sxx,syy,W,lambda);
writetable(T,'Thomason_ref2','Delimiter','\t');