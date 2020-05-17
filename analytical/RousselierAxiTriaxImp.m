function dydt = RousselierAxiTriaxImp(t,y,T,qr,dr)

tmp = RousseliercriterionAxi(T,y(3),qr,dr);

X = (y(3)/3)*dr*qr*exp(1.5*(qr/(1-y(3)))*tmp*((1+2*T)/3));

dexx = 1;
deyy = (-0.5+X)/(1+X);
dydt = [dexx; ...
        deyy; ...
        (1-y(3))*(dexx + 2*deyy)];
    
end