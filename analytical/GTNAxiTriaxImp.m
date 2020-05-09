function dydt = GTNAxiTriaxImp(t,y,T,q1,q2,q3)

tmp = GTNcriterionAxi(T,y(3),q1,q2,q3);

X = q1*q2*y(3)*sinh(0.5*q2*tmp*(1+2*T));
dexx = 1;
deyy = (X + tmp*(T-1))/(X + 2*tmp*(1-T));
dydt = [dexx; ...
        deyy; ...
        (1-y(3))*(dexx + 2*deyy)];
    
end