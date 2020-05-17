function res = RousseliercriterionAxi(T,f,qr,dr)

crit = @(alpha,T,f,qr,dr) ((alpha)*(1 - T))/(1-f) + ((2*f*dr)/3)*exp(0.5*(qr/(1-f))*alpha*(1+2*T)) - 1;
res = fzero(@(x)crit(x,T,f,qr,dr),1);

end