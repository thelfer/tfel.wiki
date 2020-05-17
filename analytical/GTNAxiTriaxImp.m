function dydt = GTNAxiTriaxImp(t,y,T,q1,q2,q3,fc,fr)

delta = ((1/q1) - fc)/(fr - fc);

if (y(3) < fc)
    fst = y(3);
else
    fst = fc + delta*(y(3) - fc);
end

tmp = GTNcriterionAxi(T,y(3),q1,q2,q3,fc,fr);

X = q1*q2*fst*sinh(0.5*q2*tmp*(1+2*T));
dexx = 1;
deyy = (X + tmp*(T-1))/(X + 2*tmp*(1-T));
dydt = [dexx; ...
        deyy; ...
        (1-y(3))*(dexx + 2*deyy)];
    
end