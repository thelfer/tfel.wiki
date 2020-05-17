function res = GTNcriterionAxi(T,f,q1,q2,q3,fc,fr)

delta = ((1/q1) - fc)/(fr - fc);

if (f < fc)
    fst = f;
else
    fst = fc + delta*(f - fc);
end

crit = @(alpha,T,fst,q1,q2,q3) (alpha^2)*(1 - T)^2 + 2*q1*fst*cosh(0.5*q2*alpha*(1+2*T)) - 1 - q3*fst^2;
res = fzero(@(x)crit(x,T,fst,q1,q2,q3),1);

end